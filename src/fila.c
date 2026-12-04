#include "fila.h"

#include <stdlib.h>

void fila_inicializar(Fila *fila) {
    fila->inicio = NULL;
    fila->fim = NULL;
}

int fila_contem(const Fila *fila, int matricula) {
    const NoFila *atual = fila->inicio;
    while (atual != NULL) {
        if (atual->estudante.matricula == matricula) {
            return 1;
        }
        atual = atual->proximo;
    }
    return 0;
}

int fila_enfileirar(Fila *fila, const Estudante *estudante) {
    if (fila == NULL || estudante == NULL) {
        return 0;
    }

    NoFila *novo = malloc(sizeof(*novo));
    if (novo == NULL) {
        return 0;
    }

    novo->estudante = *estudante;
    novo->proximo = NULL;

    if (fila->fim == NULL) {
        fila->inicio = novo;
    } else {
        fila->fim->proximo = novo;
    }
    fila->fim = novo;
    return 1;
}

int fila_desenfileirar(Fila *fila, Estudante *retirado) {
    NoFila *primeiro = fila->inicio;
    if (primeiro == NULL) {
        return 0;
    }

    if (retirado != NULL) {
        *retirado = primeiro->estudante;
    }
    fila->inicio = primeiro->proximo;
    if (fila->inicio == NULL) {
        fila->fim = NULL;
    }
    free(primeiro);
    return 1;
}

int fila_primeiro(const Fila *fila, Estudante *primeiro) {
    if (fila->inicio == NULL || primeiro == NULL) {
        return 0;
    }
    *primeiro = fila->inicio->estudante;
    return 1;
}

int fila_retirar(Fila *fila, int matricula, Estudante *retirado) {
    NoFila *anterior = NULL;
    NoFila *atual = fila->inicio;

    while (atual != NULL && atual->estudante.matricula != matricula) {
        anterior = atual;
        atual = atual->proximo;
    }
    if (atual == NULL) {
        return 0;
    }

    if (anterior == NULL) {
        fila->inicio = atual->proximo;
    } else {
        anterior->proximo = atual->proximo;
    }
    if (fila->fim == atual) {
        fila->fim = anterior;
    }
    if (retirado != NULL) {
        *retirado = atual->estudante;
    }
    free(atual);
    return 1;
}

int fila_cancelar_matricula(Fila *fila, int matricula) {
    return fila_retirar(fila, matricula, NULL);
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
