#include "verificar.h"

#ifdef VERIFICAR_ESTRUTURAS
#include <assert.h>

static void verificar_atividade(const Atividade *a) {
    const NoLista *ultimo = NULL;
    const NoFila *fim = NULL;
    int inscritos = 0, espera = 0;
    assert(a->capacidade > 0 && a->qtdInscritos >= 0 && a->qtdEspera >= 0);
    assert(a->qtdInscritos <= a->capacidade);
    assert(a->qtdEspera == 0 || a->qtdInscritos == a->capacidade);
    /* O limite pelo contador tambem detecta cadeias ciclicas. */
    for (const NoLista *p = a->inscritos.inicio; p; p = p->proximo) {
        assert(inscritos < a->qtdInscritos);
        ultimo = p;
        inscritos++;
    }
    for (const NoFila *p = a->espera.inicio; p; p = p->proximo) {
        assert(espera < a->qtdEspera);
        fim = p;
        espera++;
    }
    assert(inscritos == a->qtdInscritos && ultimo == a->inscritos.fim);
    assert(espera == a->qtdEspera && fim == a->espera.fim);
    for (const NoLista *p = a->inscritos.inicio; p; p = p->proximo) {
        assert(!fila_contem(&a->espera, p->estudante.matricula));
        for (const NoLista *q = p->proximo; q; q = q->proximo)
            assert(p->estudante.matricula != q->estudante.matricula);
    }
    for (const NoFila *p = a->espera.inicio; p; p = p->proximo)
        for (const NoFila *q = p->proximo; q; q = q->proximo)
            assert(p->estudante.matricula != q->estudante.matricula);
}

static void verificar_no(const NoABB *no, int *anterior, int *total) {
    if (!no) return;
    verificar_no(no->esquerda, anterior, total);
    assert(no->atividade.codigo > *anterior);
    *anterior = no->atividade.codigo;
    (*total)++;
    verificar_atividade(&no->atividade);
    verificar_no(no->direita, anterior, total);
}

void verificar_sistema(const Sistema *s) {
    int anterior = 0, total = 0;
    verificar_no(s->arvore.raiz, &anterior, &total);
    assert(total == s->arvore.quantidade);
    if (total <= 1) assert(abb_altura(&s->arvore) == total - 1);
    size_t seq = 0;
    const NoEvento *fim = NULL;
    for (const NoEvento *p = s->historico.inicio; p; p = p->proximo) {
        assert(seq < s->historico.quantidade && p->sequencia == seq + 1);
        assert(p->codigo > 0 && p->tipo >= EVENTO_CADASTRO && p->tipo <= EVENTO_REMOCAO);
        int sem_aluno = p->tipo == EVENTO_CADASTRO || p->tipo == EVENTO_REMOCAO ||
                        p->tipo == EVENTO_AUMENTO_CAPACIDADE;
        assert(sem_aluno ? p->matricula == 0 : p->matricula > 0);
        seq++;
        fim = p;
    }
    assert(seq == s->historico.quantidade && fim == s->historico.fim);
}
#endif
