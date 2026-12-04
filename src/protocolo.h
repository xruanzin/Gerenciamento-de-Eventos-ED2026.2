#ifndef PROTOCOLO_H
#define PROTOCOLO_H

#include "sistema.h"

/* Leitura conforme ler_linha; 0 = continuar, 1 = FIM, -1 = falta de memoria. */
int protocolo_executar_linha(Sistema *s, char *linha, int leitura);

#endif
