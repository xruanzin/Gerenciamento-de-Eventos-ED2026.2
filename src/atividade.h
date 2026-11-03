#ifndef ATIVIDADE_H
#define ATIVIDADE_H

#include "fila.h"
#include "lista.h"

#define TAM_TITULO 100

typedef struct Atividade {
    int codigo;
    char titulo[TAM_TITULO];
    int capacidade;
    int qtdInscritos;
    int qtdEspera;
    Lista inscritos;
    Fila espera;
} Atividade;

int atividade_inicializar(Atividade *atividade, int codigo,
                         int capacidade, const char *titulo);
void atividade_limpar(Atividade *atividade);

#endif
