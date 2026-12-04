/* Instrumentacao de teste ligada com --wrap no Linux. */
#include <stdio.h>
#include <stdlib.h>

void *__real_malloc(size_t tamanho);
void __real_free(void *p);

static size_t tentativas, pendentes;
static long falhar_em;

static void verificar_saldo(void) {
    if (pendentes) {
        fprintf(stderr, "Blocos pendentes: %zu\n", pendentes);
        abort();
    }
}

void *__wrap_malloc(size_t tamanho) {
    if (tentativas == 0) {
        const char *valor = getenv("ED_FALHAR_EM");
        falhar_em = valor ? strtol(valor, NULL, 10) : 0;
        atexit(verificar_saldo);
    }
    tentativas++;
    if (falhar_em > 0 && tentativas == (size_t)falhar_em) return NULL;
    void *p = __real_malloc(tamanho);
    if (p) pendentes++;
    return p;
}

void __wrap_free(void *p) {
    if (p) {
        if (!pendentes) abort();
        pendentes--;
    }
    __real_free(p);
}
