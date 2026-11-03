#include "../src/abb.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

typedef struct {
    int anterior;
    int contagem;
} Percurso;

static void conferir_ordem(const Atividade *atividade, void *contexto) {
    Percurso *percurso = contexto;
    assert(atividade->codigo > percurso->anterior);
    assert(atividade->capacidade == 2);
    assert(strcmp(atividade->titulo, "Oficina") == 0);
    percurso->anterior = atividade->codigo;
    percurso->contagem++;
}

int main(void) {
    ABB arvore;
    Percurso percurso = {0, 0};

    abb_inicializar(&arvore);
    assert(arvore.quantidade == 0);
    assert(abb_altura(&arvore) == -1);
    assert(abb_buscar(&arvore, 1) == NULL);

    for (int codigo = 1; codigo <= 300; codigo++) {
        assert(abb_inserir(&arvore, codigo, 2, "Oficina") == 1);
    }
    assert(arvore.quantidade == 300);
    assert(abb_altura(&arvore) == 299);

    for (int codigo = 1; codigo <= 300; codigo++) {
        const Atividade *atividade = abb_buscar_const(&arvore, codigo);
        assert(atividade != NULL && atividade->codigo == codigo);
    }
    assert(abb_buscar(&arvore, 301) == NULL);
    assert(abb_inserir(&arvore, 150, 3, "Duplicada") == 0);
    assert(abb_inserir(&arvore, 301, 1, "") == 0);
    assert(arvore.quantidade == 300);

    abb_em_ordem(&arvore, conferir_ordem, &percurso);
    assert(percurso.contagem == 300 && percurso.anterior == 300);

    abb_limpar(&arvore);
    assert(arvore.quantidade == 0);
    assert(abb_altura(&arvore) == -1);

    puts("ABB com 300 atividades: OK");
    return 0;
}
