#include "interface.h"
#include "verificar.h"
#include "entrada.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PARTES 5

static void imprimir_atividade(const Atividade *atividade, void *contexto) {
    (void)contexto;
    printf("ATIVIDADE %d %s %d %d %d\n", atividade->codigo,
           atividade->titulo, atividade->capacidade,
           atividade->qtdInscritos, atividade->qtdEspera);
}

static void imprimir_resumo(const Atividade *atividade, void *contexto) {
    (void)contexto;
    printf("RESUMO %d %d %d %d\n", atividade->codigo, atividade->capacidade,
           atividade->qtdInscritos, atividade->qtdEspera);
}

static int ler_partes(char *linha, char *partes[MAX_PARTES]) {
    int n = 0;
    char *parte = strtok(linha, " \t\r\n");
    while (parte != NULL) {
        if (n == MAX_PARTES) {
            return -1;
        }
        partes[n++] = parte;
        parte = strtok(NULL, " \t\r\n");
    }
    return n;
}


static int protocolo(Sistema *s, char **p, int n) {
    int codigo = 0, numero = 0;
    if (n <= 0) {
        puts("ERRO PARAMETROS");
        return 0;
    }
    const char *cmd = p[0];
    if (n == 1) {
        if (strcmp(cmd, "FIM") == 0) {
            puts("FIM");
            return 1;
        }
        if (strcmp(cmd, "ARVORE") == 0) {
            printf("ARVORE %d %d\n", s->arvore.quantidade, abb_altura(&s->arvore));
        } else if (strcmp(cmd, "HISTORICO") == 0) {
            historico_imprimir(&s->historico);
        } else if (strcmp(cmd, "LISTAR") == 0 || strcmp(cmd, "RELATORIO") == 0) {
            printf("%s %d\n", cmd, s->arvore.quantidade);
            abb_em_ordem(&s->arvore, strcmp(cmd, "LISTAR") == 0 ?
                         imprimir_atividade : imprimir_resumo, NULL);
        } else {
            puts("ERRO PARAMETROS");
        }
        return 0;
    }
    if (!ler_positivo(p[1], &codigo)) {
        puts("ERRO PARAMETROS");
        return 0;
    }
    if (n == 2 && (strcmp(cmd, "BUSCAR") == 0 || strcmp(cmd, "INSCRITOS") == 0 ||
                   strcmp(cmd, "ESPERA") == 0)) {
        const Atividade *a = abb_buscar_const(&s->arvore, codigo);
        if (a == NULL) {
            puts("ERRO ATIVIDADE_INEXISTENTE");
        } else if (strcmp(cmd, "BUSCAR") == 0) {
            imprimir_atividade(a, NULL);
        } else if (strcmp(cmd, "INSCRITOS") == 0) {
            printf("INSCRITOS %d %d", codigo, a->qtdInscritos);
            for (const NoLista *no = a->inscritos.inicio; no; no = no->proximo) {
                printf(" %d", no->estudante.matricula);
            }
            putchar('\n');
        } else {
            printf("ESPERA %d %d", codigo, a->qtdEspera);
            for (const NoFila *no = a->espera.inicio; no; no = no->proximo) {
                printf(" %d", no->estudante.matricula);
            }
            putchar('\n');
        }
        return 0;
    }
    Operacao op;
    if (n == 4 && strcmp(cmd, "CRIAR") == 0) op = CADASTRAR;
    else if (n == 4 && strcmp(cmd, "INSCRIVER") == 0) op = INSCREVER;
    else if (n == 3 && strcmp(cmd, "CANCELAR") == 0) op = CANCELAR;
    else if (n == 3 && strcmp(cmd, "AUMENTAR") == 0) op = AUMENTAR;
    else {
        puts("ERRO PARAMETROS");
        return 0;
    }
    if (!ler_positivo(p[2], &numero)) {
        puts("ERRO PARAMETROS");
        return 0;
    }
    Resultado r;
    Estado estado = sistema_operar(s, op, codigo, numero, n == 4 ? p[3] : NULL, &r);
    if (estado == SEM_MEMORIA) return -1;
    if (estado != SUCESSO) {
        const char *erros[] = {"", "PARAMETROS", "ATIVIDADE_EXISTE",
            "ATIVIDADE_INEXISTENTE", "ALUNO_DUPLICADO", "ALUNO_NAO_ENCONTRADO"};
        printf("ERRO %s\n", erros[estado]);
        return 0;
    }
    switch (r.evento) {
    case EVENTO_CADASTRO: printf("OK CRIAR %d\n", codigo); break;
    case EVENTO_INSCRICAO: printf("OK INSCRITO %d %d\n", codigo, numero); break;
    case EVENTO_ENTRADA_ESPERA:
        printf("OK ESPERA %d %d %d\n", codigo, numero, r.atividade->qtdEspera); break;
    case EVENTO_CANCEL_INSCRICAO:
        printf("OK CANCELADO_INSCRITO %d %d\n", codigo, numero); break;
    case EVENTO_CANCEL_ESPERA:
        printf("OK CANCELADO_ESPERA %d %d\n", codigo, numero); break;
    case EVENTO_AUMENTO_CAPACIDADE:
        printf("OK AUMENTAR %d %d %d\n", codigo, r.atividade->capacidade, r.promovidos); break;
    default: break;
    }
    for (const NoLista *no = r.primeiro_promovido; no; no = no->proximo) {
        printf("PROMOVIDO %d %d\n", codigo, no->estudante.matricula);
    }
    return 0;
}

static int executar_protocolo(Sistema *s) {
    int estado = 0;
    char linha[TAM_LINHA];
    int leitura;
    while ((leitura = ler_linha(linha, sizeof(linha))) != 0) {
        char *p[MAX_PARTES];
        int n = leitura < 0 ? -1 : ler_partes(linha, p);
        estado = protocolo(s, p, n);
        if (estado >= 0) verificar_sistema(s);
        if (estado != 0) break;
    }
    return estado;
}

int main(int argc, char **argv) {
    int interativo = 0, cores = 1, depurar = 0;
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--interativo") == 0 && !interativo) interativo = 1;
        else if (strcmp(argv[i], "--debug") == 0 && !depurar) depurar = 1;
        else if (strcmp(argv[i], "--sem-cores") == 0 && cores) cores = 0;
        else {
            fputs("Uso: eventos [--interativo [--debug] [--sem-cores]]\n", stderr);
            return EXIT_FAILURE;
        }
    }
    if (!interativo && (!cores || depurar)) {
        fprintf(stderr, "%s exige --interativo.\n", depurar ? "--debug" : "--sem-cores");
        return EXIT_FAILURE;
    }
    Sistema s;
    abb_inicializar(&s.arvore);
    historico_inicializar(&s.historico);
    int estado = interativo ? interface_executar(&s, cores, depurar) : executar_protocolo(&s);
    if (estado < 0) fputs("Falha de memoria.\n", stderr);
    abb_limpar(&s.arvore);
    historico_limpar(&s.historico);
    return estado < 0 || ferror(stdin) ? EXIT_FAILURE : EXIT_SUCCESS;
}
