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

    def conferir_ordem(saida, trechos):
        pos = 0
        for trecho in trechos:
            onde = saida.find(trecho, pos)
            assert onde >= 0, f"Saida ausente ou fora de ordem: {trecho}"
            pos = onde + len(trecho)

    entradas = [
        "xyz", "7",
        "1", "50", "1", "Oficina", "1", "30", "1", "Aula", "1", "70", "5", "Lab",
        "3", "50", "101", "Ana", "3", "50", "102", "Bia", "3", "50", "103", "Caio",
        "3", "50", "102", "Bia", "2", "8", "50",
        "4", "50", "101", "5", "50", "3", "7",
        "8", "30", "N", "8", "30", "S", "1", "30", "2", "Nova", "6", "0",
    ]
    saida = menu("\n".join(entradas) + "\n")
    conferir_ordem(saida, (
        "Erro: numero invalido.", "Ocupacao: 0.0%", "Posicao: 2", "matricula duplicada",
        "COM FILA DE ESPERA", "estudantes vinculados", "Inscricao cancelada: 101 - Ana",
        "Aluno promovido: 102 - Bia", "Capacidade: 1 -> 4", "Aluno promovido: 103 - Caio",
        "Capacidade total: 10", "Ocupacao: 20.0%", "Atividade mantida",
        "Atividade removida: 30", "Atividade cadastrada: 30 - Nova", "REMOCAO",
        "Total de registros: 12",
    ))

    entradas = [
        "xyz", "9", "1", "2", "99", "4",
        "5", "CRIAR 10 1 Oficina",
        "5", "INSCRIVER 10 101 Ana",
        "5", "INSCRIVER 10 102 Bruno",
        "3", "10", "4",
        "5", "CANCELAR 10 101",
        "2", "10", "3", "10", "1", "4", "4", "0",
    ]
    saida = menu("\n".join(entradas) + "\n", depurar=True)
    assert "UECE | DEPURACAO" in saida
    for opcao in ("[1] Examinar arvore de atividades", "[2] Examinar lista de inscritos",
                  "[3] Examinar fila de espera", "[4] Consultar historico de operacoes",
                  "[5] Executar comando", "[0] Sair"):
        assert opcao in saida
    for trecho in ("GERENCIAMENTO DE EVENTOS", "Inspecionar estruturas",
                   "ESTRUTURAS DE DADOS", "Ocupacao", "RELATORIO GERAL"):
        assert trecho not in saida
    conferir_ordem(saida, (
        "Atividades: 0   Inscritos: 0   Em espera: 0   Eventos: 0",
        "Erro: numero invalido.", "Erro: opcao invalida.", "Nos: 0   Altura: -1",
        "atividade nao encontrada", "Total de registros: 0",
        "OK CRIAR 10", "OK INSCRITO 10 101", "OK ESPERA 10 102 1",
        "Atividades: 1   Inscritos: 1   Em espera: 1   Eventos: 3",
        "FILA FIFO   Em espera: 1", "1. [102 - Bruno] PRIMEIRO ULTIMO",
        "Proximo: 102 - Bruno", "Total de registros: 3",
        "OK CANCELADO_INSCRITO 10 101", "PROMOVIDO 10 102",
        "Atividades: 1   Inscritos: 1   Em espera: 0   Eventos: 5",
        "LISTA DE INSCRITOS   1/1", "1. [102 - Bruno] INICIO FIM",
        "FILA FIFO   Em espera: 0", "Fila vazia.",
        "Nos: 1   Altura: 0   Folhas: 1", "Raiz: 10",
        "Em ordem: 10", "Pre-ordem: 10", "Pos-ordem: 10",
        "Total de registros: 5", "Total de registros: 5",
    ))
    assert "[101 - Ana]" not in saida
    historicos = saida.split("HISTORICO\n  SEQ")[1:]
    eventos = [linha.split() for linha in historicos[-1].splitlines()[1:]
               if linha.strip() and linha.strip()[0].isdigit()]
    assert eventos == [
        ["1", "CADASTRO", "10", "-"], ["2", "INSCRICAO", "10", "101"],
        ["3", "ENTRADA_ESPERA", "10", "102"],
        ["4", "CANCEL_INSCRICAO", "10", "101"], ["5", "PROMOCAO", "10", "102"],
    ]
    assert historicos[-1].split("Total de registros:")[0] == historicos[-2].split("Total de registros:")[0]

    arvore = menu("5\nCRIAR 50 1 A\n5\nCRIAR 30 1 B\n5\nCRIAR 70 1 C\n1\n2\n30\n0\n", True)
    conferir_ordem(arvore, ("[50]", "E [30]", "D [70]", "Nos: 3   Altura: 1   Folhas: 2",
                            "Raiz: 50   Menor: 30   Maior: 70", "Em ordem: 30 50 70",
                            "Pre-ordem: 50 30 70", "Pos-ordem: 30 70 50", "Lista vazia."))
    comandos = menu("5\nFIM extra\n5\n" + "x" * 3000 + "\n5\nARVORE\n5\nFIM\n5\nLISTAR\n", True)
    assert comandos.count("ERRO PARAMETROS") == 2
    assert "ARVORE 0 -1" in comandos and comandos.rstrip().endswith("FIM")
    assert "LISTAR 0" not in comandos
    assert menu("5\nFIM", True).rstrip().endswith("FIM")
    for entrada in ("", "1\n", "1\n1\n2\n", "8\n", "1\n1\n1\nLab\n8\n1\n"):
        menu(entrada)
    for entrada in ("", "2\n", "3\n", "5\n", "5\nARVORE"):
        menu(entrada, depurar=True)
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
    print("Menu normal, depuracao, promocao FIFO, historico, percursos e EOF: OK")


if __name__ == "__main__":
    testar_interface(Path(sys.argv[1]))
