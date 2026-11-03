#include "historico.h"

#include <stdlib.h>

void historico_inicializar(Historico *historico) {
    historico->inicio = NULL;
    historico->fim = NULL;
    historico->quantidade = 0;
}

void historico_limpar(Historico *historico) {
    NoEvento *atual = historico->inicio;
    while (atual != NULL) {
        NoEvento *proximo = atual->proximo;
        free(atual);
        atual = proximo;
    }
    historico->inicio = NULL;
    historico->fim = NULL;
    historico->quantidade = 0;
}

/*
 * TODO (segunda integrante):
 * - registrar eventos em ordem cronologica em O(1);
 * - sequencia deve comecar em 1;
 * - armazenar VALORES (nao ponteiros para nos removiveis);
 * - imprimir exatamente o contrato de HISTORICO.
 */
