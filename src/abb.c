#include "abb.h"

#include <stdlib.h>

void abb_inicializar(ABB *arvore) {
    arvore->raiz = NULL;
    arvore->quantidade = 0;
}

Atividade *abb_buscar(ABB *arvore, int codigo) {
    NoABB *atual = arvore->raiz;

    while (atual != NULL) {
        if (codigo == atual->atividade.codigo) {
            return &atual->atividade;
        }
        atual = (codigo < atual->atividade.codigo)
                    ? atual->esquerda : atual->direita;
    }
    return NULL;
}

const Atividade *abb_buscar_const(const ABB *arvore, int codigo) {
    const NoABB *atual = arvore->raiz;

    while (atual != NULL) {
        if (codigo == atual->atividade.codigo) {
            return &atual->atividade;
        }
        atual = (codigo < atual->atividade.codigo)
                    ? atual->esquerda : atual->direita;
    }
    return NULL;
}

int abb_inserir(ABB *arvore, int codigo, int capacidade, const char *titulo) {
    NoABB **posicao = &arvore->raiz;
    NoABB *novo;

    if (codigo <= 0 || capacidade <= 0 || titulo == NULL ||
        titulo[0] == '\0') {
        return 0;
    }

    while (*posicao != NULL) {
        if (codigo == (*posicao)->atividade.codigo) {
            return 0;
        }
        posicao = (codigo < (*posicao)->atividade.codigo)
                      ? &(*posicao)->esquerda : &(*posicao)->direita;
    }

    novo = malloc(sizeof(*novo));
    if (novo == NULL) {
        return -1;
    }
    if (!atividade_inicializar(&novo->atividade, codigo, capacidade, titulo)) {
        free(novo);
        return 0;
    }

    novo->esquerda = NULL;
    novo->direita = NULL;
    *posicao = novo;
    arvore->quantidade++;
    return 1;
}

int abb_remover_vazia(ABB *arvore, int codigo) {
    NoABB **lugar = &arvore->raiz;
    while (*lugar && (*lugar)->atividade.codigo != codigo) {
        lugar = codigo < (*lugar)->atividade.codigo
                    ? &(*lugar)->esquerda : &(*lugar)->direita;
    }
    NoABB *alvo = *lugar;
    if (!alvo) return 0;
    if (alvo->atividade.inscritos.inicio || alvo->atividade.espera.inicio) return -1;
    if (!alvo->esquerda || !alvo->direita) {
        *lugar = alvo->esquerda ? alvo->esquerda : alvo->direita;
    } else {
        /* Transplanta o no inteiro, mantendo as listas do sucessor. */
        NoABB **ligacao = &alvo->direita;
        while ((*ligacao)->esquerda) ligacao = &(*ligacao)->esquerda;
        NoABB *sucessor = *ligacao;
        *ligacao = sucessor->direita;
        sucessor->esquerda = alvo->esquerda;
        sucessor->direita = alvo->direita;
        *lugar = sucessor;
    }
    atividade_limpar(&alvo->atividade);
    free(alvo);
    arvore->quantidade--;
    return 1;
}

static void percorrer_no(const NoABB *no, Ordem ordem, VisitanteAtividade visitar,
                         void *contexto) {
    if (no == NULL) return;
    if (ordem == PRE_ORDEM) visitar(&no->atividade, contexto);
    percorrer_no(no->esquerda, ordem, visitar, contexto);
    if (ordem == EM_ORDEM) visitar(&no->atividade, contexto);
    percorrer_no(no->direita, ordem, visitar, contexto);
    if (ordem == POS_ORDEM) visitar(&no->atividade, contexto);
}

void abb_percorrer(const ABB *arvore, Ordem ordem, VisitanteAtividade visitar,
                   void *contexto) {
    if (visitar) percorrer_no(arvore->raiz, ordem, visitar, contexto);
}

void abb_em_ordem(const ABB *arvore, VisitanteAtividade visitar, void *contexto) {
    abb_percorrer(arvore, EM_ORDEM, visitar, contexto);
}

static int altura_no(const NoABB *no) {
    int esquerda;
    int direita;
    if (no == NULL) {
        return -1;
    }
    esquerda = altura_no(no->esquerda);
    direita = altura_no(no->direita);
    return 1 + ((esquerda > direita) ? esquerda : direita);
}

int abb_altura(const ABB *arvore) {
    return altura_no(arvore->raiz);
}

static void limpar_no(NoABB *no) {
    if (no == NULL) {
        return;
    }
    limpar_no(no->esquerda);
    limpar_no(no->direita);
    atividade_limpar(&no->atividade);
    free(no);
}

void abb_limpar(ABB *arvore) {
    limpar_no(arvore->raiz);
    arvore->raiz = NULL;
    arvore->quantidade = 0;
}
