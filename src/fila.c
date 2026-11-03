#include "fila.h"

#include <stdlib.h>

void fila_inicializar(Fila *fila) {
    fila->inicio = NULL;
    fila->fim = NULL;
}

void fila_limpar(Fila *fila) {
    NoFila *atual = fila->inicio;
    while (atual != NULL) {
        NoFila *proximo = atual->proximo;
        free(atual);
        atual = proximo;
    }
    fila->inicio = NULL;
    fila->fim = NULL;
}

/*
 * TODO (segunda integrante):
 * - busca por matricula, enfileirar no fim, desenfileirar do inicio;
 * - consultar o primeiro sem remover;
 * - cancelar por matricula no inicio, meio ou fim, mantendo FIFO.
 */
