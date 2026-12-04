#include "interface.h"
#include "entrada.h"
#include "verificar.h"
#include "protocolo.h"
#include "persistencia.h"

#include <stdio.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

#define DIVISOR "------------------------------------------------------------"

typedef struct {
    long long capacidade, inscritos, espera;
    int lotadas;
} Totais;

static int campo(const char *rotulo, char *valor, size_t tamanho) {
    printf("%s: ", rotulo);
    fflush(stdout);
    int lido = ler_linha(valor, tamanho);
    if (lido < 0) puts("Erro: entrada muito longa ou invalida.");
    return lido;
}

static int numero(const char *rotulo, int *valor, int aceita_zero) {
    char linha[64];
    int lido = campo(rotulo, linha, sizeof(linha));
    if (lido != 1) return lido;
    if (aceita_zero && linha[0] && strspn(linha, "0") == strlen(linha)) {
        *valor = 0;
        return 1;
    }
    if (ler_positivo(linha, valor)) return 1;
    puts("Erro: numero invalido.");
    return -1;
}

static void somar(const Atividade *a, void *ctx) {
    Totais *t = ctx;
    t->capacidade += a->capacidade;
    t->inscritos += a->qtdInscritos;
    t->espera += a->qtdEspera;
    if (a->qtdInscritos == a->capacidade) t->lotadas++;
}

static const char *situacao(const Atividade *a) {
    if (a->qtdEspera) return "COM FILA DE ESPERA";
    if (a->qtdInscritos == a->capacidade) return "LOTADA";
    if (5LL * a->qtdInscritos >= 4LL * a->capacidade) return "QUASE LOTADA";
    return "DISPONIVEL";
}

typedef struct {
    int linhas, cores;
} ResumoVisual;

static void ocupacao(const Atividade *a, void *ctx) {
    ResumoVisual *resumo = ctx;
    if (resumo->linhas >= 5) return;
    int blocos = (int)(10LL * a->qtdInscritos / a->capacidade);
    const char *cor = "";
    if (resumo->cores) {
        if (a->qtdInscritos == a->capacidade) cor = "\033[31m";
        else if (blocos >= 8) cor = "\033[33m";
        else cor = "\033[32m";
    }
    printf(" %5d  %s[", a->codigo, cor);
    for (int i = 0; i < 10; i++) putchar(i < blocos ? '#' : '-');
    printf("]%s  %d/%-5d  %s\n", resumo->cores ? "\033[0m" : "",
           a->qtdInscritos, a->capacidade, a->titulo);
    resumo->linhas++;
}

static void painel(const ABB *arvore, const Totais *totais, int cores) {
    printf("\n%s\n%s UECE | GERENCIAMENTO DE EVENTOS       2026.2%s\n%s\n",
           DIVISOR, cores ? "\033[36m" : "", cores ? "\033[0m" : "", DIVISOR);
    double taxa = totais->capacidade ? 100.0 * totais->inscritos / totais->capacidade : 0;
    printf(" Atividades %d   Inscritos %lld   Espera %lld   Vagas %lld\n",
           arvore->quantidade, totais->inscritos, totais->espera,
           totais->capacidade - totais->inscritos);
    printf(" Ocupacao %.1f%%\n", taxa);
    ResumoVisual resumo = {0, cores};
    if (!arvore->raiz) puts(" Nenhuma atividade cadastrada.");
    else abb_em_ordem(arvore, ocupacao, &resumo);
    if (arvore->quantidade > resumo.linhas)
        printf(" Outras atividades: %d. Consulte [02].\n", arvore->quantidade - resumo.linhas);
    puts(DIVISOR);
    puts(" [01] Cadastrar atividade     [06] Historico\n"
         " [02] Consultar atividades    [07] Relatorio geral\n"
         " [03] Inscrever estudante     [08] Remover atividade\n"
         " [04] Cancelar inscricao      [00] Sair\n"
         " [05] Aumentar capacidade");
}

static void linha_atividade(const Atividade *a, void *ctx) {
    (void)ctx;
    printf("%5d  %-22s  %d/%-8d %6d %6d  %s\n", a->codigo, a->titulo,
           a->qtdInscritos, a->capacidade, a->qtdEspera,
           a->capacidade - a->qtdInscritos, situacao(a));
}

static void codigo(const Atividade *a, void *ctx) {
    (void)ctx;
    printf(" %d", a->codigo);
}

static int desenhar(const NoABB *no, int nivel, const char *lado) {
    if (!no) return 0;
    /* Limita a margem; o nivel identifica a profundidade em ramos longos. */
    printf("%*s%s[%d]", nivel < 12 ? 2 * nivel : 24, "", lado, no->atividade.codigo);
    if (nivel >= 12) printf(" (nivel %d)", nivel);
    putchar('\n');
    int folhas = desenhar(no->esquerda, nivel + 1, "E ");
    folhas += desenhar(no->direita, nivel + 1, "D ");
    return folhas + (!no->esquerda && !no->direita);
}

static void arvore_visual(const ABB *arvore) {
    puts("\nARVORE BINARIA DE BUSCA");
    int folhas = desenhar(arvore->raiz, 0, "");
    printf("Nos: %d   Altura: %d   Folhas: %d\n",
           arvore->quantidade, abb_altura(arvore), folhas);
    if (!arvore->raiz) { puts("Arvore vazia."); return; }
    const NoABB *menor = arvore->raiz, *maior = arvore->raiz;
    while (menor->esquerda) menor = menor->esquerda;
    while (maior->direita) maior = maior->direita;
    printf("Raiz: %d   Menor: %d   Maior: %d\n", arvore->raiz->atividade.codigo,
           menor->atividade.codigo, maior->atividade.codigo);
    const char *rotulos[] = {"Em ordem", "Pre-ordem", "Pos-ordem"};
    for (Ordem ordem = EM_ORDEM; ordem <= POS_ORDEM; ordem++) {
        printf("%s:", rotulos[ordem]);
        abb_percorrer(arvore, ordem, codigo, NULL);
        putchar('\n');
    }
}

static int estruturas(const ABB *arvore, int escolha) {
    int id;
    int lido = numero("Codigo da atividade", &id, 0);
    if (lido != 1) return lido;
    const Atividade *a = abb_buscar_const(arvore, id);
    if (!a) { puts("Erro: atividade nao encontrada."); return -1; }
    printf("\nAtividade: %d - %s\n", id, a->titulo);
    int pos = 0;
    if (escolha == 2) {
        printf("LISTA DE INSCRITOS   %d/%d\n", a->qtdInscritos, a->capacidade);
        for (const NoLista *p = a->inscritos.inicio; p; p = p->proximo)
            printf(" %d. [%d - %s]%s%s ->\n", ++pos, p->estudante.matricula, p->estudante.nome,
                   p == a->inscritos.inicio ? " INICIO" : "", p == a->inscritos.fim ? " FIM" : "");
    } else {
        printf("FILA FIFO   Em espera: %d\n", a->qtdEspera);
        for (const NoFila *p = a->espera.inicio; p; p = p->proximo)
            printf(" %d. [%d - %s]%s%s ->\n", ++pos, p->estudante.matricula, p->estudante.nome,
                   p == a->espera.inicio ? " PRIMEIRO" : "", p == a->espera.fim ? " ULTIMO" : "");
    }
    puts(" NULL");
    if (escolha == 2 && !a->inscritos.inicio) puts("Lista vazia.");
    if (escolha == 3) {
        if (a->espera.inicio)
            printf("Proximo: %d - %s\n", a->espera.inicio->estudante.matricula,
                   a->espera.inicio->estudante.nome);
        else puts("Fila vazia.");
    }
    return 1;
}

static void historico_visual(const Historico *h) {
    puts("\nHISTORICO\n  SEQ  OPERACAO             ATIVIDADE  MATRICULA");
    for (const NoEvento *p = h->inicio; p; p = p->proximo) {
        printf("%5zu  %-20s %8d  ", p->sequencia, historico_nome(p->tipo), p->codigo);
        if (p->matricula) printf("%d\n", p->matricula);
        else puts("-");
    }
    printf("Total de registros: %zu\n", h->quantidade);
}

static void resultado_visual(const Resultado *r, int id, int valor, const char *texto) {
    const Atividade *a = r->atividade;
    switch (r->evento) {
    case EVENTO_CADASTRO:
        printf("Atividade cadastrada: %d - %s\nCapacidade: %d\n", id, texto, valor); return;
    case EVENTO_REMOCAO: printf("Atividade removida: %d\n", id); return;
    case EVENTO_INSCRICAO: printf("Inscricao confirmada: "); break;
    case EVENTO_CANCEL_INSCRICAO: printf("Inscricao cancelada: "); break;
    case EVENTO_CANCEL_ESPERA: printf("Reserva cancelada: "); break;
    case EVENTO_ENTRADA_ESPERA:
        printf("Aluno adicionado a fila: %d - %s\nPosicao: %d\n",
               r->aluno.matricula, r->aluno.nome, a->qtdEspera); return;
    case EVENTO_AUMENTO_CAPACIDADE:
        printf("Capacidade: %d -> %d\n", a->capacidade - valor, a->capacidade); break;
    default: return;
    }
    if (r->evento != EVENTO_AUMENTO_CAPACIDADE)
        printf("%d - %s\n", r->aluno.matricula, r->aluno.nome);
    for (const NoLista *p = r->primeiro_promovido; p; p = p->proximo)
        printf("Aluno promovido: %d - %s\n", p->estudante.matricula, p->estudante.nome);
    if (r->evento == EVENTO_AUMENTO_CAPACIDADE) printf("Total promovido: %d\n", r->promovidos);
    printf("Inscritos: %d/%d   Em espera: %d   Vagas: %d\n", a->qtdInscritos,
           a->capacidade, a->qtdEspera, a->capacidade - a->qtdInscritos);
}

static int alterar(Sistema *s, Operacao op) {
    int id, valor = 0;
    char texto[TAM_LINHA] = "";
    int lido = numero("Codigo da atividade", &id, 0);
    if (lido != 1) return lido;
    if (op == REMOVER) {
        const Atividade *a = abb_buscar_const(&s->arvore, id);
        if (!a) { puts("Erro: atividade nao encontrada."); return -1; }
        if (a->qtdInscritos || a->qtdEspera) {
            puts("Erro: a atividade possui estudantes vinculados."); return -1;
        }
        printf("Atividade: %d - %s\n", id, a->titulo);
        lido = campo("Remover atividade? [S/N]", texto, sizeof(texto));
        if (lido != 1) return lido;
        if (strcmp(texto, "S") && strcmp(texto, "s")) {
            puts("Atividade mantida."); return 1;
        }
    } else {
        const char *rotulo = op == CADASTRAR ? "Capacidade" :
                             op == AUMENTAR ? "Vagas adicionais" : "Matricula";
        lido = numero(rotulo, &valor, 0);
        if (lido != 1) return lido;
        if (op == CADASTRAR || op == INSCREVER) {
            lido = campo(op == CADASTRAR ? "Titulo (uma palavra)" : "Nome (uma palavra)",
                         texto, sizeof(texto));
            if (lido != 1) return lido;
        }
    }
    Resultado r;
    Estado estado = sistema_operar(s, op, id, valor, texto, &r);
    if (estado == SEM_MEMORIA) return -2;
    if (estado != SUCESSO) {
        const char *erros[] = {"", "parametros invalidos", "atividade ja cadastrada",
            "atividade nao encontrada", "matricula duplicada", "aluno nao encontrado",
            "a atividade possui estudantes vinculados"};
        printf("Erro: %s.\n", erros[estado]);
    } else {
        resultado_visual(&r, id, valor, texto);
    }
    return 1;
}

static void painel_debug(const Sistema *s, const Totais *t, int cores) {
    printf("\n%s UECE | DEPURACAO%s\n%s\n",
           cores ? "\033[36m" : "", cores ? "\033[0m" : "", DIVISOR);
    printf(" Atividades: %d   Inscritos: %lld   Em espera: %lld   Eventos: %zu\n\n",
           s->arvore.quantidade, t->inscritos, t->espera, s->historico.quantidade);
    puts(" [1] Examinar arvore de atividades\n"
         " [2] Examinar lista de inscritos\n"
         " [3] Examinar fila de espera\n"
         " [4] Consultar historico de operacoes\n"
         " [5] Executar comando\n"
         " [6] Reiniciar dados\n"
         " [0] Sair");
}

static int comando_debug(Sistema *s) {
    char linha[TAM_LINHA];
    printf("Comando: ");
    fflush(stdout);
    int leitura = ler_linha(linha, sizeof(linha));
    if (leitura == 0) return 0;
    int estado = protocolo_executar_linha(s, linha, leitura);
    if (estado < 0) return -2;
    return estado == 1 ? 0 : 1;
}

static int opcao_debug(Sistema *s, int opcao) {
    switch (opcao) {
    case 0: return 0;
    case 1: arvore_visual(&s->arvore); break;
    case 2:
    case 3: return estruturas(&s->arvore, opcao);
    case 4: historico_visual(&s->historico); break;
    case 5: return comando_debug(s);
    case 6: {
        char resposta[16];
        int lido = campo("Apagar todos os dados? [S/N]", resposta, sizeof(resposta));
        if (lido != 1) return lido;
        if (!strcmp(resposta, "S") || !strcmp(resposta, "s")) {
            abb_limpar(&s->arvore);
            historico_limpar(&s->historico);
            if (!persistencia_salvar(s)) {
                fputs("Erro: nao foi possivel salvar os dados. Estado anterior preservado.\n", stderr);
                return -3;
            }
            puts("Dados reiniciados.");
        }
        break;
    }
    default: puts("Erro: opcao invalida."); break;
    }
    return 1;
}

int interface_executar(Sistema *s, int cores, int depurar) {
#ifdef _WIN32
    HANDLE saida = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD modo = 0;
    cores = cores && GetConsoleMode(saida, &modo) &&
            SetConsoleMode(saida, modo | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
#else
    cores = cores && isatty(STDOUT_FILENO);
#endif
    int continuar = 1;
    while (continuar != 0 && continuar != -2 && continuar != -3) {
        Totais t = {0};
        abb_em_ordem(&s->arvore, somar, &t);
        if (depurar) painel_debug(s, &t, cores);
        else painel(&s->arvore, &t, cores);
        int opcao;
        continuar = numero("Opcao", &opcao, 1);
        if (continuar != 1) continue;
        size_t eventos = s->historico.quantidade;
        if (depurar) continuar = opcao_debug(s, opcao);
        else switch (opcao) {
        case 0: continuar = 0; break;
        case 1: continuar = alterar(s, CADASTRAR); break;
        case 2:
            puts("\n  COD  ATIVIDADE                INSCRITOS   ESPERA  VAGAS  SITUACAO");
            abb_em_ordem(&s->arvore, linha_atividade, NULL); break;
        case 3: continuar = alterar(s, INSCREVER); break;
        case 4: continuar = alterar(s, CANCELAR); break;
        case 5: continuar = alterar(s, AUMENTAR); break;
        case 6: historico_visual(&s->historico); break;
        case 7:
            printf("\nRELATORIO GERAL\nAtividades: %d\nCapacidade total: %lld\n"
                   "Inscritos: %lld\nEm espera: %lld\nVagas disponiveis: %lld\n"
                   "Ocupacao: %.1f%%\nAtividades lotadas: %d\n", s->arvore.quantidade,
                   t.capacidade, t.inscritos, t.espera, t.capacidade - t.inscritos,
                   t.capacidade ? 100.0 * t.inscritos / t.capacidade : 0.0, t.lotadas);
            break;
        case 8: continuar = alterar(s, REMOVER); break;
        default: puts("Erro: opcao invalida."); break;
        }
        if (continuar == -2 || continuar == -3) break;
        verificar_sistema(s);
        if (s->historico.quantidade > eventos && !persistencia_salvar(s)) {
            fputs("Erro: nao foi possivel salvar os dados. Estado anterior preservado.\n", stderr);
            continuar = -3;
        }
    }
#ifdef _WIN32
    if (cores) SetConsoleMode(saida, modo);
#endif
    return continuar == -2 ? -1 : continuar == -3 ? -2 : 0;
}
