#ifndef FILA_H
#define FILA_H

#include "estudante.h"

/* Fila encadeada FIFO com inicio e fim. */
typedef struct NoFila {
    Estudante estudante;
    struct NoFila *proximo;
} NoFila;

typedef struct {
    NoFila *inicio;
    NoFila *fim;
} Fila;

void fila_inicializar(Fila *fila);
void fila_limpar(Fila *fila);

/* PENDENTE: implementacao da segunda integrante. */
int fila_contem(const Fila *fila, int matricula);
int fila_enfileirar(Fila *fila, const Estudante *estudante);
int fila_desenfileirar(Fila *fila, Estudante *retirado);
int fila_primeiro(const Fila *fila, Estudante *primeiro);
int fila_cancelar_matricula(Fila *fila, int matricula);

#endif
