#ifndef LISTA_H
#define LISTA_H

#include "estudante.h"

typedef struct NoLista {
    Estudante estudante;
    struct NoLista *proximo;
} NoLista;

typedef struct {
    NoLista *inicio;
    NoLista *fim;
} Lista;

void lista_inicializar(Lista *lista);
int lista_contem(const Lista *lista, int matricula);
int lista_adicionar_fim(Lista *lista, const Estudante *estudante);
int lista_remover_matricula(Lista *lista, int matricula);
int lista_retirar(Lista *lista, int matricula, Estudante *retirado);
void lista_limpar(Lista *lista);

#endif
