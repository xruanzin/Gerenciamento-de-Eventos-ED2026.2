#include "interface.h"
#include "verificar.h"
#include "entrada.h"
#include "protocolo.h"
#include "persistencia.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int executar_protocolo(Sistema *s) {
    int estado = 0;
    char linha[TAM_LINHA];
    int leitura;
    while ((leitura = ler_linha(linha, sizeof(linha))) != 0) {
        estado = protocolo_executar_linha(s, linha, leitura);
        if (estado >= 0) verificar_sistema(s);
        if (estado != 0) break;
    }
    return estado;
}

int main(int argc, char **argv) {
    int interativo = 0, cores = 1, depurar = 0;
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--interativo") == 0 && !interativo) interativo = 1;
        else if (strcmp(argv[i], "--debug") == 0 && !depurar) depurar = 1;
        else if (strcmp(argv[i], "--sem-cores") == 0 && cores) cores = 0;
        else {
            fputs("Uso: eventos [--interativo [--debug] [--sem-cores]]\n", stderr);
            return EXIT_FAILURE;
        }
    }
    if (!interativo && (!cores || depurar)) {
        fprintf(stderr, "%s exige --interativo.\n", depurar ? "--debug" : "--sem-cores");
        return EXIT_FAILURE;
    }
    Sistema s;
    abb_inicializar(&s.arvore);
    historico_inicializar(&s.historico);
    int estado;
    if (interativo) {
        if (persistencia_abrir(&s)) {
            verificar_sistema(&s);
            estado = interface_executar(&s, cores, depurar);
            persistencia_fechar();
        } else estado = -2;
    } else estado = executar_protocolo(&s);
    if (estado == -1) fputs("Falha de memoria.\n", stderr);
    abb_limpar(&s.arvore);
    historico_limpar(&s.historico);
    return estado < 0 || ferror(stdin) ? EXIT_FAILURE : EXIT_SUCCESS;
}
