#include "entrada.h"

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

/* Apenas inteiros positivos em notacao decimal. */
int ler_positivo(const char *texto, int *numero) {
    const unsigned char *p = (const unsigned char *)texto;
    char *fim;
    long valor;

    if (texto[0] == '\0') {
        return 0;
    }
    for (; *p != '\0'; p++) {
        if (!isdigit(*p)) {
            return 0;
        }
    }

    errno = 0;
    valor = strtol(texto, &fim, 10);
    if (errno == ERANGE || *fim != '\0' || valor <= 0 || valor > INT_MAX) {
        return 0;
    }
    *numero = (int)valor;
    return 1;
}

int ler_linha(char *linha, size_t tamanho) {
    size_t usados = 0;
    int invalida = 0;
    int ch;
    while ((ch = getchar()) != EOF && ch != '\n') {
        if (ch == '\0' || usados + 1 >= tamanho) {
            invalida = 1;
        } else {
            linha[usados++] = (char)ch;
        }
    }
    if (ch == EOF && usados == 0 && !invalida) {
        return 0;
    }
    if (usados > 0 && linha[usados - 1] == '\r') {
        usados--;
    }
    linha[usados] = '\0';
    return invalida ? -1 : 1;
}
