#include "lista.h"

#include <stdlib.h>

void lista_inicializar(Lista *lista) {
    lista->inicio = NULL;
    lista->fim = NULL;
}

int lista_contem(const Lista *lista, int matricula) {
    const NoLista *atual = lista->inicio;
    while (atual != NULL) {
        if (atual->estudante.matricula == matricula) {
            return 1;
        }
        atual = atual->proximo;
    }
    return 0;
}

int lista_adicionar_fim(Lista *lista, const Estudante *estudante) {
    if (lista == NULL || estudante == NULL) {
        return 0;
    }

    NoLista *novo = malloc(sizeof(*novo));
    if (novo == NULL) {
        return 0;
    }

    novo->estudante = *estudante;
    novo->proximo = NULL;

    if (lista->fim == NULL) {
        lista->inicio = novo;
    } else {
        lista->fim->proximo = novo;
    }
    lista->fim = novo;
    return 1;
}

int lista_retirar(Lista *lista, int matricula, Estudante *retirado) {
    NoLista *anterior = NULL;
    NoLista *atual = lista->inicio;

    while (atual != NULL && atual->estudante.matricula != matricula) {
        anterior = atual;
        atual = atual->proximo;
    }
    if (atual == NULL) {
        return 0;
    }

    if (anterior == NULL) {
        lista->inicio = atual->proximo;
    } else {
        anterior->proximo = atual->proximo;
    }

    if (lista->fim == atual) {
        lista->fim = anterior;
    }
    if (retirado != NULL) {
        *retirado = atual->estudante;
    }
    free(atual);
    return 1;
}

int lista_remover_matricula(Lista *lista, int matricula) {
    return lista_retirar(lista, matricula, NULL);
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
