#include "../src/abb.h"
#include "../src/historico.h"

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAM_LINHA 2048
#define MAX_PARTES 5

/* Valida numeros inteiros positivos sem aceitar sinal ou letras. */
static int ler_positivo(const char *texto, int *numero) {
    const unsigned char *p = (const unsigned char *)texto;
    char *fim;
    long valor;

    if (texto[0] == '\0') {
        return 0;
    }
    for (; *p != '\0'; p++) {
        if (!isdigit(*p)) {
            return 0;
        }
    }

    errno = 0;
    valor = strtol(texto, &fim, 10);
    if (errno == ERANGE || *fim != '\0' || valor <= 0 || valor > INT_MAX) {
        return 0;
    }
    *numero = (int)valor;
    return 1;
}

static int texto_valido(const char *texto, size_t limite) {
    size_t n = strlen(texto);
    return n > 0 && n < limite;
}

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

static void falha_memoria(void) {
    fputs("Falha de memoria.\n", stderr);
    exit(EXIT_FAILURE);
}

static void registrar(Historico *historico, TipoEvento tipo,
                     int codigo, int matricula) {
    if (!historico_registrar(historico, tipo, codigo, matricula)) {
        falha_memoria();
    }
}

static void erro_parametros(void) {
    puts("ERRO PARAMETROS");
}

static Atividade *buscar_existente(ABB *arvore, int codigo) {
    Atividade *atividade = abb_buscar(arvore, codigo);
    if (atividade == NULL) {
        puts("ERRO ATIVIDADE_INEXISTENTE");
    }
    return atividade;
}

/*
 * Integracao: ligar ao projeto depois que os TADs Lista, Fila e Historico
 * estiverem implementados. Esta copia nao e compilada pelo Makefile.
 */
static int executar(char *partes[MAX_PARTES], int n, ABB *arvore,
                    Historico *historico) {
    const char *comando;
    int codigo, numero;
    Atividade *atividade;

    if (n < 0 || n == 0) {
        erro_parametros();
        return 0;
    }

    comando = partes[0];

    if (strcmp(comando, "FIM") == 0) {
        if (n != 1) {
            erro_parametros();
            return 0;
        }
        puts("FIM");
        return 1;
    }

    if (strcmp(comando, "CRIAR") == 0) {
        int resultado;
        if (n != 4 || !ler_positivo(partes[1], &codigo) ||
            !ler_positivo(partes[2], &numero) ||
            !texto_valido(partes[3], TAM_TITULO)) {
            erro_parametros();
            return 0;
        }
        if (abb_buscar(arvore, codigo) != NULL) {
            puts("ERRO ATIVIDADE_EXISTE");
            return 0;
        }
        resultado = abb_inserir(arvore, codigo, numero, partes[3]);
        if (resultado == -1) {
            falha_memoria();
        }
        if (resultado == 0) {
            erro_parametros();
            return 0;
        }
        registrar(historico, EVENTO_CADASTRO, codigo, 0);
        printf("OK CRIAR %d\n", codigo);
        return 0;
    }

    if (strcmp(comando, "LISTAR") == 0) {
        if (n != 1) {
            erro_parametros();
            return 0;
        }
        printf("LISTAR %d\n", arvore->quantidade);
        abb_em_ordem(arvore, imprimir_atividade, NULL);
        return 0;
    }

    if (strcmp(comando, "ARVORE") == 0) {
        if (n != 1) {
            erro_parametros();
            return 0;
        }
        printf("ARVORE %d %d\n", arvore->quantidade, abb_altura(arvore));
        return 0;
    }

    if (strcmp(comando, "RELATORIO") == 0) {
        if (n != 1) {
            erro_parametros();
            return 0;
        }
        printf("RELATORIO %d\n", arvore->quantidade);
        abb_em_ordem(arvore, imprimir_resumo, NULL);
        return 0;
    }

    if (strcmp(comando, "HISTORICO") == 0) {
        if (n != 1) {
            erro_parametros();
            return 0;
        }
        historico_imprimir(historico);
        return 0;
    }

    if (strcmp(comando, "BUSCAR") == 0 ||
        strcmp(comando, "INSCRITOS") == 0 ||
        strcmp(comando, "ESPERA") == 0) {
        if (n != 2 || !ler_positivo(partes[1], &codigo)) {
            erro_parametros();
            return 0;
        }
        atividade = buscar_existente(arvore, codigo);
        if (atividade == NULL) {
            return 0;
        }
        if (strcmp(comando, "BUSCAR") == 0) {
            imprimir_atividade(atividade, NULL);
        } else if (strcmp(comando, "INSCRITOS") == 0) {
            const NoLista *no = atividade->inscritos.inicio;
            printf("INSCRITOS %d %d", codigo, atividade->qtdInscritos);
            while (no != NULL) {
                printf(" %d", no->estudante.matricula);
                no = no->proximo;
            }
            putchar('\n');
        } else {
            const NoFila *no = atividade->espera.inicio;
            printf("ESPERA %d %d", codigo, atividade->qtdEspera);
            while (no != NULL) {
                printf(" %d", no->estudante.matricula);
                no = no->proximo;
            }
            putchar('\n');
        }
        return 0;
    }

    if (strcmp(comando, "INSCRIVER") == 0) {
        if (n != 4 || !ler_positivo(partes[1], &codigo) ||
            !ler_positivo(partes[2], &numero) ||
            !texto_valido(partes[3], TAM_NOME)) {
            erro_parametros();
            return 0;
        }
        atividade = buscar_existente(arvore, codigo);
        if (atividade == NULL) {
            return 0;
        }
        if (lista_contem(&atividade->inscritos, numero) ||
            fila_contem(&atividade->espera, numero)) {
            puts("ERRO ALUNO_DUPLICADO");
            return 0;
        }

        Estudante estudante;
        estudante.matricula = numero;
        memcpy(estudante.nome, partes[3], strlen(partes[3]) + 1);
        if (atividade->qtdInscritos < atividade->capacidade) {
            if (!lista_adicionar_fim(&atividade->inscritos, &estudante)) {
                falha_memoria();
            }
            atividade->qtdInscritos++;
            registrar(historico, EVENTO_INSCRICAO, codigo, numero);
            printf("OK INSCRITO %d %d\n", codigo, numero);
        } else {
            if (!fila_enfileirar(&atividade->espera, &estudante)) {
                falha_memoria();
            }
            atividade->qtdEspera++;
            registrar(historico, EVENTO_ENTRADA_ESPERA, codigo, numero);
            printf("OK ESPERA %d %d %d\n",
                   codigo, numero, atividade->qtdEspera);
        }
        return 0;
    }

    if (strcmp(comando, "CANCELAR") == 0 ||
        strcmp(comando, "AUMENTAR") == 0) {
        if (n != 3 || !ler_positivo(partes[1], &codigo) ||
            !ler_positivo(partes[2], &numero)) {
            erro_parametros();
            return 0;
        }
        atividade = buscar_existente(arvore, codigo);
        if (atividade == NULL) {
            return 0;
        }
        if (strcmp(comando, "AUMENTAR") == 0 &&
            numero > INT_MAX - atividade->capacidade) {
            erro_parametros();
            return 0;
        }
        if (strcmp(comando, "CANCELAR") == 0) {
            if (lista_contem(&atividade->inscritos, numero)) {
                if (!lista_remover_matricula(&atividade->inscritos, numero)) {
                    falha_memoria();
                }
                atividade->qtdInscritos--;
                registrar(historico, EVENTO_CANCEL_INSCRICAO, codigo, numero);
                printf("OK CANCELADO_INSCRITO %d %d\n", codigo, numero);

                if (atividade->qtdEspera > 0) {
                    Estudante primeiro;
                    Estudante retirado;
                    if (!fila_primeiro(&atividade->espera, &primeiro)) {
                        falha_memoria();
                    }
                    if (!lista_adicionar_fim(&atividade->inscritos, &primeiro)) {
                        falha_memoria();
                    }
                    if (!fila_desenfileirar(&atividade->espera, &retirado)) {
                        falha_memoria();
                    }
                    atividade->qtdEspera--;
                    atividade->qtdInscritos++;
                    registrar(historico, EVENTO_PROMOCAO,
                             codigo, retirado.matricula);
                    printf("PROMOVIDO %d %d\n", codigo, retirado.matricula);
                }
            } else if (fila_contem(&atividade->espera, numero)) {
                if (!fila_cancelar_matricula(&atividade->espera, numero)) {
                    falha_memoria();
                }
                atividade->qtdEspera--;
                registrar(historico, EVENTO_CANCEL_ESPERA, codigo, numero);
                printf("OK CANCELADO_ESPERA %d %d\n", codigo, numero);
            } else {
                puts("ERRO ALUNO_NAO_ENCONTRADO");
            }
            return 0;
        }

        atividade->capacidade += numero;
        registrar(historico, EVENTO_AUMENTO_CAPACIDADE, codigo, 0);
        int vagas = atividade->capacidade - atividade->qtdInscritos;
        int k = atividade->qtdEspera < vagas ? atividade->qtdEspera : vagas;
        printf("OK AUMENTAR %d %d %d\n",
               codigo, atividade->capacidade, k);
        for (int i = 0; i < k; i++) {
            Estudante primeiro;
            Estudante retirado;
            if (!fila_primeiro(&atividade->espera, &primeiro)) {
                falha_memoria();
            }
            if (!lista_adicionar_fim(&atividade->inscritos, &primeiro)) {
                falha_memoria();
            }
            if (!fila_desenfileirar(&atividade->espera, &retirado)) {
                falha_memoria();
            }
            atividade->qtdEspera--;
            atividade->qtdInscritos++;
            registrar(historico, EVENTO_PROMOCAO,
                     codigo, retirado.matricula);
            printf("PROMOVIDO %d %d\n", codigo, retirado.matricula);
        }
        return 0;
    }

    erro_parametros();
    return 0;
}

int main(void) {
    ABB arvore;
    Historico historico;
    char linha[TAM_LINHA];

    abb_inicializar(&arvore);
    historico_inicializar(&historico);

    while (fgets(linha, sizeof(linha), stdin) != NULL) {
        char *partes[MAX_PARTES] = {NULL};
        int n;

        /*
         * Uma linha pode terminar em EOF sem '\n'. So rejeitamos
         * quando o buffer encheu e ainda existem caracteres nela.
         */
        if (strchr(linha, '\n') == NULL &&
            strlen(linha) == sizeof(linha) - 1) {
            int ch = getchar();
            if (ch != '\n' && ch != EOF) {
                while (ch != '\n' && ch != EOF) {
                    ch = getchar();
                }
                erro_parametros();
                continue;
            }
        }

        n = ler_partes(linha, partes);
        if (executar(partes, n, &arvore, &historico)) {
            break;
        }
    }

    abb_limpar(&arvore);
    historico_limpar(&historico);
    return 0;
}
