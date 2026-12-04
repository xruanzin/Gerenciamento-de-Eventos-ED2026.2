"""Cenários de terminal sem cores. Também usados pelo modelo do protocolo."""

import subprocess
import sys
from pathlib import Path


def testar_interface(executavel):
    def menu(entrada, depurar=False):
        args = [str(executavel.resolve()), "--interativo", "--sem-cores"]
        if depurar:
            args.append("--debug")
        p = subprocess.run(args,
                           input=entrada, capture_output=True, text=True, timeout=15, check=True)
        assert not p.stderr and "\x1b" not in p.stdout
        return p.stdout

    normal = menu("9\n6\n7\n0\n")
    assert "Inspecionar estruturas" not in normal and "ESTRUTURAS DE DADOS" not in normal
    assert "Erro: opcao invalida." in normal and "Total de registros: 0" in normal
    assert "RELATORIO GERAL" in normal
    isolado = subprocess.run([str(executavel.resolve()), "--debug"], input="",
                             text=True, capture_output=True, timeout=15)
    assert isolado.returncode != 0 and not isolado.stdout

    entradas = [
        "xyz", "9", "1", "9", "0", "9", "3", "99", "7",
        "1", "50", "1", "Oficina", "1", "30", "1", "Aula", "1", "70", "5", "Lab",
        "3", "50", "101", "Ana", "3", "50", "102", "Bia", "3", "50", "103", "Caio",
        "3", "50", "102", "Bia", "2", "9", "3", "50", "8", "50",
        "4", "50", "101", "9", "2", "50", "5", "50", "3", "9", "3", "50",
        "7", "9", "1", "8", "30", "N", "8", "30", "S", "1", "30", "2", "Nova",
        "6", "0",
    ]
    saida = menu("\n".join(entradas) + "\n", depurar=True)
    assert "[09] Inspecionar estruturas" in saida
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
    for entrada in ("", "1\n", "1\n1\n2\n", "8\n", "1\n1\n1\nLab\n8\n1\n"):
        menu(entrada)
    menu("9\n", depurar=True)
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
