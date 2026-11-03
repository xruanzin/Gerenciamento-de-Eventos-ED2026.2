#include "lista.h"

#include <stdlib.h>

void lista_inicializar(Lista *lista) {
    lista->inicio = NULL;
    lista->fim = NULL;
}

void lista_limpar(Lista *lista) {
    NoLista *atual = lista->inicio;
    while (atual != NULL) {
        NoLista *proximo = atual->proximo;
        free(atual);
        atual = proximo;
    }
    lista->inicio = NULL;
    lista->fim = NULL;
}

/*
 * TODO (segunda integrante):
 * - lista_contem: buscar matricula, inclusive no meio.
 * - lista_adicionar_fim: alocar no e atualizar inicio/fim.
 * - lista_remover_matricula: remover inicio, meio ou fim
 *   sem deixar o ponteiro fim apontar para memoria liberada.
 */
