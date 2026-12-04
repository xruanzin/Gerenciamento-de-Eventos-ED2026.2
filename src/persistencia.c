#include "persistencia.h"
#include "entrada.h"

#include <errno.h>
#include <stdio.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
#else
#include <fcntl.h>
#include <sys/file.h>
#include <unistd.h>
#endif

#define ARQUIVO "eventos.estado"
#define TEMPORARIO "eventos.estado.tmp"
#define BLOQUEIO "eventos.estado.lock"
#define VERSAO "ED2026_ESTADO_1"

#ifdef _WIN32
static HANDLE trava = INVALID_HANDLE_VALUE;
#else
static int trava = -1;
#endif

static int bloquear(void) {
#ifdef _WIN32
    trava = CreateFileA(BLOQUEIO, GENERIC_READ | GENERIC_WRITE, 0, NULL,
                       OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    return trava != INVALID_HANDLE_VALUE;
#else
    trava = open(BLOQUEIO, O_CREAT | O_RDWR, 0600);
    if (trava < 0) return 0;
    if (flock(trava, LOCK_EX | LOCK_NB) == 0) return 1;
    close(trava);
    trava = -1;
    return 0;
#endif
}

void persistencia_fechar(void) {
#ifdef _WIN32
    if (trava != INVALID_HANDLE_VALUE) CloseHandle(trava);
    trava = INVALID_HANDLE_VALUE;
#else
    if (trava >= 0) close(trava);
    trava = -1;
#endif
}

static void escrever_atividade(const Atividade *a, void *ctx) {
    FILE *f = ctx;
    fprintf(f, "A %d %d %d %d %s\n", a->codigo, a->capacidade,
            a->qtdInscritos, a->qtdEspera, a->titulo);
    for (const NoLista *p = a->inscritos.inicio; p; p = p->proximo)
        fprintf(f, "I %d %s\n", p->estudante.matricula, p->estudante.nome);
    for (const NoFila *p = a->espera.inicio; p; p = p->proximo)
        fprintf(f, "E %d %s\n", p->estudante.matricula, p->estudante.nome);
}

int persistencia_salvar(const Sistema *s) {
    FILE *f = fopen(TEMPORARIO, "wb");
    if (!f) return 0;
    fprintf(f, "%s\n", VERSAO);
    /* A pre-ordem permite reconstruir a mesma ABB por insercao. */
    abb_percorrer(&s->arvore, PRE_ORDEM, escrever_atividade, f);
    for (const NoEvento *p = s->historico.inicio; p; p = p->proximo)
        fprintf(f, "H %s %d %d\n", historico_nome(p->tipo), p->codigo, p->matricula);
    fputs("FIM\n", f);
    int ok = !ferror(f);
    if (fclose(f) != 0) ok = 0;
    if (ok) {
#ifdef _WIN32
        ok = MoveFileExA(TEMPORARIO, ARQUIVO,
                         MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != 0;
#else
        ok = rename(TEMPORARIO, ARQUIVO) == 0;
#endif
    }
    if (!ok) remove(TEMPORARIO);
    return ok;
}

/* Linhas completas e sem NUL; rejeita arquivos truncados ou malformados. */
static int ler_registro(FILE *f, char linha[512], char *p[6]) {
    size_t n = 0;
    int ch;
    while ((ch = fgetc(f)) != EOF && ch != '\n') {
        if (ch == 0 || n == 511) return -1;
        linha[n++] = (char)ch;
    }
    if (ch == EOF) return n == 0 && !ferror(f) ? 0 : -1;
    linha[n] = '\0';
    int partes = 0;
    for (char *t = strtok(linha, " \t\r"); t; t = strtok(NULL, " \t\r")) {
        if (partes == 6) return -1;
        p[partes++] = t;
    }
    return partes ? partes : -1;
}

static int contador(const char *texto, int *n) {
    if (strcmp(texto, "0") == 0) {
        *n = 0;
        return 1;
    }
    return ler_positivo(texto, n);
}

static int ler_alunos(FILE *f, Atividade *a, int total, int espera) {
    for (int i = 0; i < total; i++) {
        char linha[512], *p[6];
        Estudante aluno;
        if (ler_registro(f, linha, p) != 3 ||
            strcmp(p[0], espera ? "E" : "I") != 0 ||
            !ler_positivo(p[1], &aluno.matricula) || strlen(p[2]) >= TAM_NOME ||
            lista_contem(&a->inscritos, aluno.matricula) ||
            fila_contem(&a->espera, aluno.matricula)) return 0;
        strcpy(aluno.nome, p[2]);
        if (espera) {
            if (!fila_enfileirar(&a->espera, &aluno)) return 0;
            a->qtdEspera++;
        } else {
            if (!lista_adicionar_fim(&a->inscritos, &aluno)) return 0;
            a->qtdInscritos++;
        }
    }
    return 1;
}

static int ler_atividade(FILE *f, Sistema *s, char *p[6]) {
    int codigo, capacidade, inscritos, espera;
    if (!ler_positivo(p[1], &codigo) || !ler_positivo(p[2], &capacidade) ||
        !contador(p[3], &inscritos) || !contador(p[4], &espera) ||
        inscritos > capacidade || (espera && inscritos != capacidade) ||
        strlen(p[5]) >= TAM_TITULO ||
        abb_inserir(&s->arvore, codigo, capacidade, p[5]) != 1) return 0;
    Atividade *a = abb_buscar(&s->arvore, codigo);
    return ler_alunos(f, a, inscritos, 0) && ler_alunos(f, a, espera, 1);
}

static int ler_evento(Sistema *s, char *p[6]) {
    int codigo, matricula;
    if (!ler_positivo(p[2], &codigo) || !contador(p[3], &matricula)) return 0;
    for (TipoEvento tipo = EVENTO_CADASTRO; tipo <= EVENTO_REMOCAO; tipo++) {
        if (strcmp(p[1], historico_nome(tipo)) != 0) continue;
        int sem_aluno = tipo == EVENTO_CADASTRO || tipo == EVENTO_AUMENTO_CAPACIDADE ||
                        tipo == EVENTO_REMOCAO;
        if (sem_aluno ? matricula != 0 : matricula <= 0) return 0;
        return historico_registrar(&s->historico, tipo, codigo, matricula);
    }
    return 0;
}

static int carregar(FILE *f, Sistema *s) {
    char linha[512], *p[6];
    if (ler_registro(f, linha, p) != 1 || strcmp(p[0], VERSAO) != 0) return 0;
    int n, historico = 0;
    while ((n = ler_registro(f, linha, p)) > 0) {
        if (n == 1 && strcmp(p[0], "FIM") == 0)
            return fgetc(f) == EOF && !ferror(f);
        if (n == 6 && strcmp(p[0], "A") == 0 && !historico) {
            if (!ler_atividade(f, s, p)) return 0;
        } else if (n == 4 && strcmp(p[0], "H") == 0) {
            historico = 1;
            if (!ler_evento(s, p)) return 0;
        } else return 0;
    }
    return 0;
}

int persistencia_abrir(Sistema *s) {
    if (!bloquear()) {
        fputs("Erro: dados em uso por outra sessao ou diretorio indisponivel.\n", stderr);
        return 0;
    }
    FILE *f = fopen(ARQUIVO, "rb");
    if (!f && errno == ENOENT) return 1;
    int ok = f && carregar(f, s);
    if (f && fclose(f) != 0) ok = 0;
    if (!ok) {
        fputs("Erro: nao foi possivel carregar eventos.estado. Arquivo preservado.\n", stderr);
        persistencia_fechar();
    }
    return ok;
}
