#ifndef ENTRADA_H
#define ENTRADA_H

#include <stddef.h>

#define TAM_LINHA 2048

/* 1 = linha completa, 0 = EOF, -1 = linha invalida. */
int ler_linha(char *linha, size_t tamanho);
int ler_positivo(const char *texto, int *numero);

#endif
