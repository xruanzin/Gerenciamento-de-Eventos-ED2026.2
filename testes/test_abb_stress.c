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

static void testar_remocao(void) {
    ABB arvore;
    abb_inicializar(&arvore);
    assert(!abb_remover_vazia(&arvore, 42));
    int codigos[] = {50, 30, 80, 60, 90, 65, 10, 40};
    for (size_t i = 0; i < sizeof(codigos) / sizeof(*codigos); i++)
        assert(abb_inserir(&arvore, codigos[i], 1, "Lab") == 1);

    Atividade *sucessor = abb_buscar(&arvore, 60);
    Estudante ana = {1, "Ana"}, bia = {2, "Bia"};
    assert(lista_adicionar_fim(&sucessor->inscritos, &ana));
    assert(fila_enfileirar(&sucessor->espera, &bia));
    sucessor->qtdInscritos = sucessor->qtdEspera = 1;
    assert(abb_remover_vazia(&arvore, 60) == -1);
    assert(abb_remover_vazia(&arvore, 50) == 1);
    assert(&arvore.raiz->atividade == sucessor);
    assert(abb_buscar(&arvore, 65) != NULL);
    assert(sucessor->inscritos.fim->estudante.matricula == 1);
    assert(sucessor->espera.fim->estudante.matricula == 2);
    assert(abb_remover_vazia(&arvore, 30) == 1); /* sucessor imediato */
    assert(abb_remover_vazia(&arvore, 40) == 1); /* um filho */
    assert(abb_remover_vazia(&arvore, 10) == 1); /* folha */
    assert(arvore.quantidade == 4 && abb_altura(&arvore) == 2);
    abb_limpar(&arvore);
    assert(abb_inserir(&arvore, 50, 2, "Nova") == 1);
    assert(abb_remover_vazia(&arvore, 50) == 1);
    assert(arvore.quantidade == 0 && abb_altura(&arvore) == -1);
}

int main(void) {
    testar_remocao();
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
