#include "atividade.h"

#include <string.h>

int atividade_inicializar(Atividade *atividade, int codigo,
                         int capacidade, const char *titulo) {
    size_t tamanho;

    if (atividade == NULL || titulo == NULL || codigo <= 0 || capacidade <= 0) {
        return 0;
    }

    tamanho = strlen(titulo);
    if (tamanho == 0 || tamanho >= TAM_TITULO) {
        return 0;
    }

    atividade->codigo = codigo;
    memcpy(atividade->titulo, titulo, tamanho + 1);
    atividade->capacidade = capacidade;
    atividade->qtdInscritos = 0;
    atividade->qtdEspera = 0;
    lista_inicializar(&atividade->inscritos);
    fila_inicializar(&atividade->espera);
    return 1;
}

void atividade_limpar(Atividade *atividade) {
    if (atividade == NULL) {
        return;
    }
    lista_limpar(&atividade->inscritos);
    fila_limpar(&atividade->espera);
    atividade->qtdInscritos = 0;
    atividade->qtdEspera = 0;
}
