"""Cenários de terminal sem cores. Também usados pelo modelo do protocolo."""

import subprocess
import sys
from pathlib import Path


def testar_interface(executavel):
    def menu(entrada):
        p = subprocess.run([str(executavel.resolve()), "--interativo", "--sem-cores"],
                           input=entrada, capture_output=True, text=True, timeout=15, check=True)
        assert not p.stderr and "\x1b" not in p.stdout
        return p.stdout

    entradas = [
        "xyz", "6", "1", "6", "0", "6", "3", "99", "8",
        "1", "50", "1", "Oficina", "1", "30", "1", "Aula", "1", "70", "5", "Lab",
        "3", "50", "101", "Ana", "3", "50", "102", "Bia", "3", "50", "103", "Caio",
        "3", "50", "102", "Bia", "2", "6", "3", "50", "9", "50",
        "4", "50", "101", "6", "2", "50", "5", "50", "3", "6", "3", "50",
        "8", "6", "1", "9", "30", "N", "9", "30", "S", "1", "30", "2", "Nova",
        "7", "0",
    ]
    saida = menu("\n".join(entradas) + "\n")
    pos = 0
    for trecho in (
        "Erro: numero invalido.", "Nos: 0   Altura: -1", "atividade nao encontrada",
        "Ocupacao: 0.0%", "Posicao: 2", "matricula duplicada", "COM FILA DE ESPERA",
        "1. [102 - Bia] PRIMEIRO", "2. [103 - Caio] ULTIMO", "Proximo: 102 - Bia",
        "estudantes vinculados", "Inscricao cancelada: 101 - Ana", "Aluno promovido: 102 - Bia",
        "1. [102 - Bia] INICIO FIM", "Capacidade: 1 -> 4", "Aluno promovido: 103 - Caio",
        "FILA FIFO   Em espera: 0", "Capacidade total: 10", "Ocupacao: 20.0%",
        "Nos: 3   Altura: 1   Folhas: 2", "Raiz: 50   Menor: 30   Maior: 70",
        "Em ordem: 30 50 70", "Pre-ordem: 50 30 70", "Pos-ordem: 30 70 50",
        "Atividade mantida", "Atividade removida: 30", "Atividade cadastrada: 30 - Nova",
        "REMOCAO", "Total de registros: 12",
    ):
        onde = saida.find(trecho, pos)
        assert onde >= 0, f"Saida ausente ou fora de ordem: {trecho}"
        pos = onde + len(trecho)
    for entrada in ("", "1\n", "1\n1\n2\n", "6\n", "9\n", "1\n1\n1\nLab\n9\n1\n"):
        menu(entrada)
    cheia = ["1", "1", "5", "A"]
    for i in range(1, 6):
        cheia += ["3", "1", str(i), "Aluno", "2"]
    saida = menu("\n".join(cheia + ["0"]))
    for trecho in ("DISPONIVEL", "QUASE LOTADA", "  LOTADA"):
        assert trecho in saida
    nomes = ["Atividade_" + str(i) for i in range(6)]
    criar = [campo for i, nome in enumerate(nomes, 1) for campo in ("1", str(i), "2", nome)]
    saida = menu("\n".join(criar + ["2", "0"]))
    tabela = saida.split("SITUACAO\n", 1)[1].split("----", 1)[0]
    assert "Outras atividades: 1" in saida and all(nome in tabela for nome in nomes)
    print("Menu, percursos, ocupacao, remocao e EOF: OK")


if __name__ == "__main__":
    testar_interface(Path(sys.argv[1]))
