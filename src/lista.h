#ifndef LISTA_H
#define LISTA_H

#include "estudante.h"

/* Lista simplesmente encadeada com inicio e fim. */
typedef struct NoLista {
    Estudante estudante;
    struct NoLista *proximo;
} NoLista;

typedef struct {
    NoLista *inicio;
    NoLista *fim;
} Lista;

void lista_inicializar(Lista *lista);
void lista_limpar(Lista *lista);

/* PENDENTE: implementacao da segunda integrante. */
int lista_contem(const Lista *lista, int matricula);
int lista_adicionar_fim(Lista *lista, const Estudante *estudante);
int lista_remover_matricula(Lista *lista, int matricula);

#endif
