#include "sistema.h"

#include <limits.h>
#include <string.h>

static Estado registrar(Historico *h, TipoEvento tipo, int codigo, int matricula) {
    return historico_registrar(h, tipo, codigo, matricula) ? SUCESSO : SEM_MEMORIA;
}

static Estado inscrever(Atividade *a, Historico *h, int matricula,
                        const char *nome, Resultado *r) {
    if (lista_contem(&a->inscritos, matricula) || fila_contem(&a->espera, matricula)) {
        return ALUNO_DUPLICADO;
    }
    r->aluno.matricula = matricula;
    strcpy(r->aluno.nome, nome);
    if (a->qtdInscritos < a->capacidade) {
        if (!lista_adicionar_fim(&a->inscritos, &r->aluno)) {
            return SEM_MEMORIA;
        }
        a->qtdInscritos++;
        r->evento = EVENTO_INSCRICAO;
    } else {
        if (!fila_enfileirar(&a->espera, &r->aluno)) {
            return SEM_MEMORIA;
        }
        a->qtdEspera++;
        r->evento = EVENTO_ENTRADA_ESPERA;
    }
    return registrar(h, r->evento, a->codigo, matricula);
}

static Estado promover(Atividade *a, Historico *h, Resultado *r) {
    Estudante primeiro;
    while (a->qtdInscritos < a->capacidade && fila_primeiro(&a->espera, &primeiro)) {
        if (!lista_adicionar_fim(&a->inscritos, &primeiro)) {
            return SEM_MEMORIA;
        }
        fila_desenfileirar(&a->espera, NULL);
        a->qtdInscritos++;
        a->qtdEspera--;
        if (r->promovidos == 0) {
            r->primeiro_promovido = a->inscritos.fim;
        }
        r->promovidos++;
        if (!historico_registrar(h, EVENTO_PROMOCAO, a->codigo, primeiro.matricula)) {
            return SEM_MEMORIA;
        }
    }
    return SUCESSO;
}

static Estado cancelar(Atividade *a, Historico *h, int matricula, Resultado *r) {
    if (lista_retirar(&a->inscritos, matricula, &r->aluno)) {
        a->qtdInscritos--;
        r->evento = EVENTO_CANCEL_INSCRICAO;
    } else if (fila_retirar(&a->espera, matricula, &r->aluno)) {
        a->qtdEspera--;
        r->evento = EVENTO_CANCEL_ESPERA;
    } else {
        return ALUNO_NAO_ENCONTRADO;
    }
    if (!historico_registrar(h, r->evento, a->codigo, matricula)) {
        return SEM_MEMORIA;
    }
    return r->evento == EVENTO_CANCEL_INSCRICAO ? promover(a, h, r) : SUCESSO;
}

Estado sistema_operar(Sistema *s, Operacao op, int codigo, int numero,
                      const char *texto, Resultado *r) {
    *r = (Resultado){0};
    if (codigo <= 0 || (op != REMOVER && numero <= 0)) {
        return PARAMETROS;
    }
    if (op == CADASTRAR || op == INSCREVER) {
        size_t limite = op == CADASTRAR ? TAM_TITULO : TAM_NOME;
        if (texto == NULL || !*texto || strlen(texto) >= limite ||
            strpbrk(texto, " \r\n\t") != NULL) {
            return PARAMETROS;
        }
    }
    if (op == CADASTRAR) {
        int inseriu = abb_inserir(&s->arvore, codigo, numero, texto);
        if (inseriu <= 0) {
            return inseriu == 0 ? ATIVIDADE_EXISTE : SEM_MEMORIA;
        }
        r->evento = EVENTO_CADASTRO;
        return registrar(&s->historico, r->evento, codigo, 0);
    }
    if (op == REMOVER) {
        int removeu = abb_remover_vazia(&s->arvore, codigo);
        if (removeu == 0) return ATIVIDADE_INEXISTENTE;
        if (removeu < 0) return ATIVIDADE_OCUPADA;
        r->evento = EVENTO_REMOCAO;
        return registrar(&s->historico, r->evento, codigo, 0);
    }
    Atividade *a = abb_buscar(&s->arvore, codigo);
    if (a == NULL) {
        return ATIVIDADE_INEXISTENTE;
    }
    r->atividade = a;
    switch (op) {
    case INSCREVER:
        return inscrever(a, &s->historico, numero, texto, r);
    case CANCELAR:
        return cancelar(a, &s->historico, numero, r);
    case AUMENTAR:
        if (numero > INT_MAX - a->capacidade) {
            return PARAMETROS;
        }
        a->capacidade += numero;
        r->evento = EVENTO_AUMENTO_CAPACIDADE;
        if (!historico_registrar(&s->historico, r->evento, codigo, 0)) {
            return SEM_MEMORIA;
        }
        return promover(a, &s->historico, r);
    default:
        return PARAMETROS;
    }
}
