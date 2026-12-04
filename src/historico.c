#include "historico.h"

#include <stdio.h>
#include <stdlib.h>

static const char *const tipos[] = {
    "CADASTRO",
    "INSCRICAO",
    "ENTRADA_ESPERA",
    "CANCEL_INSCRICAO",
    "CANCEL_ESPERA",
    "PROMOCAO",
    "AUMENTO_CAPACIDADE",
    "REMOCAO"
};

void historico_inicializar(Historico *historico) {
    historico->inicio = NULL;
    historico->fim = NULL;
    historico->quantidade = 0;
}

int historico_registrar(Historico *historico, TipoEvento tipo,
                       int codigo, int matricula) {
    if (historico == NULL || tipo < EVENTO_CADASTRO ||
        tipo > EVENTO_REMOCAO) {
        return 0;
    }

    NoEvento *novo = malloc(sizeof(*novo));
    if (novo == NULL) {
        return 0;
    }

    novo->sequencia = historico->quantidade + 1;
    novo->tipo = tipo;
    novo->codigo = codigo;
    novo->matricula = matricula;
    novo->proximo = NULL;

    if (historico->fim == NULL) {
        historico->inicio = novo;
    } else {
        historico->fim->proximo = novo;
    }

    historico->fim = novo;
    historico->quantidade++;
    return 1;
}

const char *historico_nome(TipoEvento tipo) {
    return tipos[tipo];
}

void historico_imprimir(const Historico *historico) {
    printf("HISTORICO %zu\n", historico->quantidade);

    for (const NoEvento *atual = historico->inicio;
         atual != NULL; atual = atual->proximo) {
        printf("EVENTO %zu %s %d %d\n", atual->sequencia,
               tipos[atual->tipo], atual->codigo, atual->matricula);
    }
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
