#ifndef PERSISTENCIA_H
#define PERSISTENCIA_H

#include "sistema.h"

/* Uma sessao interativa por diretorio. O protocolo nao usa estes arquivos. */
int persistencia_abrir(Sistema *s);
int persistencia_salvar(const Sistema *s);
void persistencia_fechar(void);

#endif
