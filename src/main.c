#include "abb.h"
#include "historico.h"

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
 * Implementados nesta etapa: CRIAR, BUSCAR, LISTAR, ARVORE, RELATORIO,
 * consultas vazias e FIM. Demais comandos aguardam os TADs da colega.
 * Nao usar esta versao como entrega final antes da integracao.
 */
static int executar(char *partes[MAX_PARTES], int n, ABB *arvore) {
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
            fputs("Falha na alocacao de memoria.\n", stderr);
            exit(EXIT_FAILURE);
        }
        if (resultado == 0) {
            erro_parametros();
            return 0;
        }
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
        /* TODO: substituir pela consulta real ao historico da equipe. */
        puts("HISTORICO 0");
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
            /* TODO: percorrer a lista encadeada na etapa de integracao. */
            printf("INSCRITOS %d 0\n", codigo);
        } else {
            /* TODO: percorrer a fila FIFO na etapa de integracao. */
            printf("ESPERA %d 0\n", codigo);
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
        if (buscar_existente(arvore, codigo) == NULL) {
            return 0;
        }
        /* TODO: integrar lista/fila e registrar evento. */
        erro_parametros();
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
        /* TODO: implementar cancelamento, aumento e promocoes FIFO. */
        erro_parametros();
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
        if (executar(partes, n, &arvore)) {
            break;
        }
    }

    abb_limpar(&arvore);
    historico_limpar(&historico);
    return 0;
}
