#ifndef VERIFICAR_H
#define VERIFICAR_H

#include "sistema.h"

#ifdef VERIFICAR_ESTRUTURAS
void verificar_sistema(const Sistema *s);
#else
#define verificar_sistema(s) ((void)0)
#endif

#endif
