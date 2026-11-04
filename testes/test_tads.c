#include "../src/lista.h"
#include "../src/fila.h"
#include "../src/historico.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

static Estudante aluno(int matricula, const char *nome) {
    Estudante e;
    e.matricula = matricula;
    strcpy(e.nome, nome);
    return e;
}

static void testar_lista(void) {
    Lista lista;
    Estudante a = aluno(101, "Ana");
    Estudante b = aluno(102, "Bia");
    Estudante c = aluno(103, "Caio");
    Estudante d = aluno(104, "Dani");

    lista_inicializar(&lista);
    assert(lista.inicio == NULL && lista.fim == NULL);
    assert(!lista_contem(&lista, 101));
    assert(!lista_remover_matricula(&lista, 101));

    assert(lista_adicionar_fim(&lista, &a));
    assert(lista_adicionar_fim(&lista, &b));
    assert(lista_adicionar_fim(&lista, &c));
    assert(lista_adicionar_fim(&lista, &d));
    assert(lista_contem(&lista, 103));
    assert(lista.inicio->estudante.matricula == 101);
    assert(lista.fim->estudante.matricula == 104);

    assert(lista_remover_matricula(&lista, 102)); /* meio */
    assert(!lista_contem(&lista, 102));
    assert(lista.inicio->proximo->estudante.matricula == 103);

    assert(lista_remover_matricula(&lista, 101)); /* inicio */
    assert(lista.inicio->estudante.matricula == 103);

    assert(lista_remover_matricula(&lista, 104)); /* fim */
    assert(lista.fim->estudante.matricula == 103);
    assert(lista.fim->proximo == NULL);

    assert(lista_remover_matricula(&lista, 103)); /* unico no */
    assert(lista.inicio == NULL && lista.fim == NULL);
    lista_limpar(&lista);
}

static void testar_fila(void) {
    Fila fila;
    Estudante a = aluno(201, "Ana");
    Estudante b = aluno(202, "Bia");
    Estudante c = aluno(203, "Caio");
    Estudante d = aluno(204, "Dani");
    Estudante retirado;

    fila_inicializar(&fila);
    assert(!fila_desenfileirar(&fila, &retirado));
    assert(!fila_primeiro(&fila, &retirado));
    assert(!fila_cancelar_matricula(&fila, 201));

    assert(fila_enfileirar(&fila, &a));
    assert(fila_enfileirar(&fila, &b));
    assert(fila_enfileirar(&fila, &c));
    assert(fila_enfileirar(&fila, &d));
    assert(fila_contem(&fila, 202));

    assert(fila_cancelar_matricula(&fila, 202)); /* meio */
    assert(!fila_contem(&fila, 202));
    assert(fila_primeiro(&fila, &retirado));
    assert(retirado.matricula == 201);

    assert(fila_cancelar_matricula(&fila, 201)); /* inicio */
    assert(fila_primeiro(&fila, &retirado));
    assert(retirado.matricula == 203);

    assert(fila_cancelar_matricula(&fila, 204)); /* fim */
    assert(fila.inicio == fila.fim);
    assert(fila.fim->estudante.matricula == 203);
    assert(fila.fim->proximo == NULL);

    assert(fila_enfileirar(&fila, &d)); /* depois de remover o fim */
    assert(fila_desenfileirar(&fila, &retirado));
    assert(retirado.matricula == 203);
    assert(fila_desenfileirar(&fila, &retirado));
    assert(retirado.matricula == 204);
    assert(fila.inicio == NULL && fila.fim == NULL);
    fila_limpar(&fila);
}

static void testar_historico(void) {
    Historico historico;
    historico_inicializar(&historico);

    assert(historico.quantidade == 0);
    assert(historico_registrar(&historico, EVENTO_CADASTRO, 10, 0));
    assert(historico_registrar(&historico, EVENTO_INSCRICAO, 10, 101));
    assert(historico_registrar(&historico, EVENTO_ENTRADA_ESPERA, 10, 102));
    assert(historico_registrar(&historico, EVENTO_CANCEL_INSCRICAO, 10, 101));
    assert(historico_registrar(&historico, EVENTO_PROMOCAO, 10, 102));

    assert(historico.quantidade == 5);
    const NoEvento *primeiro = historico.inicio;
    const NoEvento *ultimo = historico.fim;
    assert(primeiro != NULL && primeiro->sequencia == 1);
    assert(primeiro->tipo == EVENTO_CADASTRO);
    assert(primeiro->matricula == 0);
    assert(ultimo != NULL && ultimo->sequencia == 5);
    assert(ultimo->tipo == EVENTO_PROMOCAO);
    assert(ultimo->matricula == 102);
    assert(ultimo->proximo == NULL);

    historico_limpar(&historico);
    assert(historico.inicio == NULL && historico.fim == NULL);
    assert(historico.quantidade == 0);
}

int main(void) {
    testar_lista();
    testar_fila();
    testar_historico();
    puts("TADs: OK");
    return 0;
}
