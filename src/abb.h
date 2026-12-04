#ifndef ABB_H
#define ABB_H

#include "atividade.h"

typedef struct NoABB {
    Atividade atividade;
    struct NoABB *esquerda;
    struct NoABB *direita;
} NoABB;

typedef struct {
    NoABB *raiz;
    int quantidade;
} ABB;

typedef void (*VisitanteAtividade)(const Atividade *atividade, void *contexto);

void abb_inicializar(ABB *arvore);
Atividade *abb_buscar(ABB *arvore, int codigo);
const Atividade *abb_buscar_const(const ABB *arvore, int codigo);
/* 1 = inserido; 0 = codigo existente ou dados invalidos; -1 = falta de memoria. */
int abb_inserir(ABB *arvore, int codigo, int capacidade, const char *titulo);
/* 1 = removida, 0 = ausente, -1 = possui estudantes. */
int abb_remover_vazia(ABB *arvore, int codigo);
typedef enum { EM_ORDEM, PRE_ORDEM, POS_ORDEM } Ordem;
void abb_percorrer(const ABB *arvore, Ordem ordem, VisitanteAtividade visitar, void *contexto);
void abb_em_ordem(const ABB *arvore, VisitanteAtividade visitar, void *contexto);
int abb_altura(const ABB *arvore);
void abb_limpar(ABB *arvore);

#endif
