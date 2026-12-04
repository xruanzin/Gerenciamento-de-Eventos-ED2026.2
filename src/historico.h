#ifndef HISTORICO_H
#define HISTORICO_H

#include <stddef.h>

typedef enum {
    EVENTO_CADASTRO,
    EVENTO_INSCRICAO,
    EVENTO_ENTRADA_ESPERA,
    EVENTO_CANCEL_INSCRICAO,
    EVENTO_CANCEL_ESPERA,
    EVENTO_PROMOCAO,
    EVENTO_AUMENTO_CAPACIDADE,
    EVENTO_REMOCAO
} TipoEvento;

typedef struct NoEvento {
    size_t sequencia;
    TipoEvento tipo;
    int codigo;
    int matricula;
    struct NoEvento *proximo;
} NoEvento;

typedef struct {
    NoEvento *inicio;
    NoEvento *fim;
    size_t quantidade;
} Historico;

void historico_inicializar(Historico *historico);
int historico_registrar(Historico *historico, TipoEvento tipo,
                       int codigo, int matricula);
const char *historico_nome(TipoEvento tipo);
void historico_imprimir(const Historico *historico);
void historico_limpar(Historico *historico);

#endif
