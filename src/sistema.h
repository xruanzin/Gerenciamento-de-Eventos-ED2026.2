#ifndef SISTEMA_H
#define SISTEMA_H

#include "abb.h"
#include "historico.h"

typedef struct {
    ABB arvore;
    Historico historico;
} Sistema;

typedef enum { CADASTRAR, INSCREVER, CANCELAR, AUMENTAR, REMOVER } Operacao;
typedef enum {
    SUCESSO, PARAMETROS, ATIVIDADE_EXISTE, ATIVIDADE_INEXISTENTE,
    ALUNO_DUPLICADO, ALUNO_NAO_ENCONTRADO, ATIVIDADE_OCUPADA, SEM_MEMORIA
} Estado;

typedef struct {
    TipoEvento evento;
    Atividade *atividade;
    Estudante aluno;
    /* Trecho da lista acrescentado pelas promocoes desta operacao. */
    const NoLista *primeiro_promovido;
    int promovidos;
} Resultado;

Estado sistema_operar(Sistema *sistema, Operacao operacao, int codigo,
                      int numero, const char *texto, Resultado *resultado);

#endif
