"""Cenários de terminal sem cores. Também usados pelo modelo do protocolo."""

import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path


def testar_interface(executavel):
    def menu(entrada, depurar=False, pasta=None):
        args = [str(executavel.resolve()), "--interativo", "--sem-cores"]
        if depurar:
            args.append("--debug")
        if pasta is None:
            with tempfile.TemporaryDirectory() as temporario:
                return menu(entrada, depurar, Path(temporario))
        p = subprocess.run(args, cwd=pasta,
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

    with tempfile.TemporaryDirectory() as temporario:
        pasta = Path(temporario)
        arquivo = pasta / "eventos.estado"
        menu("1\n50\n1\nOficina\n1\n30\n2\nAula\n1\n70\n1\nLab\n"
             "3\n50\n101\nAna\n3\n50\n102\nBruno\n3\n50\n103\nCarla\n0\n", pasta=pasta)
        original = arquivo.read_bytes()
        saida = menu("1\n2\n50\n3\n50\n4\n0\n", True, pasta)
        conferir_ordem(saida, (
            "Raiz: 50   Menor: 30   Maior: 70", "Pre-ordem: 50 30 70",
            "1. [101 - Ana] INICIO FIM", "1. [102 - Bruno] PRIMEIRO",
            "2. [103 - Carla] ULTIMO", "Proximo: 102 - Bruno", "Total de registros: 6",
        ))
        assert arquivo.read_bytes() == original
        saida = menu("5\nCANCELAR 50 101\n0\n", True, pasta)
        assert "PROMOVIDO 50 102" in saida
        saida = menu("2\n50\n3\n50\n4\n0\n", True, pasta)
        conferir_ordem(saida, ("1. [102 - Bruno] INICIO FIM",
                               "1. [103 - Carla] PRIMEIRO ULTIMO",
                               "CANCEL_INSCRICAO", "PROMOCAO", "Total de registros: 8"))
        assert "[101 - Ana]" not in saida
        saida = menu("5\nAUMENTAR 50 1\n0\n", True, pasta)
        assert "PROMOVIDO 50 103" in saida
        saida = menu("6\n7\n0\n", pasta=pasta)
        assert "Total de registros: 10" in saida and "Em espera: 0" in saida
        saida = menu("2\n50\n3\n50\n0\n", True, pasta)
        conferir_ordem(saida, ("1. [102 - Bruno] INICIO", "2. [103 - Carla] FIM", "Fila vazia."))
        original = arquivo.read_bytes()
        oficial = subprocess.run([str(executavel.resolve())], cwd=pasta,
                                 input="ARVORE\nHISTORICO\nCRIAR 99 1 Teste\nFIM\n",
                                 capture_output=True, text=True, check=True, timeout=15)
        assert oficial.stdout.splitlines() == ["ARVORE 0 -1", "HISTORICO 0", "OK CRIAR 99", "FIM"]
        assert arquivo.read_bytes() == original
        menu("6\nN\n0\n", True, pasta)
        assert arquivo.read_bytes() == original
        menu("6\nS\n0\n", True, pasta)
        assert "Atividades: 0   Inscritos: 0   Em espera: 0   Eventos: 0" in menu("0\n", True, pasta)
        # O fechamento forcado da janela nao depende da opcao Sair.
        p = subprocess.Popen([str(executavel.resolve()), "--interativo", "--sem-cores"],
                             cwd=pasta, stdin=subprocess.PIPE, stdout=subprocess.PIPE,
                             stderr=subprocess.PIPE)
        try:
            p.stdin.write(b"1\n10\n1\nOficina\n")
            p.stdin.flush()
            # O segundo painel so aparece depois de salvar; o prompt faz fflush.
            def aguardar_painel():
                paineis = 0
                while paineis < 2:
                    linha = p.stdout.readline()
                    assert linha, "Programa encerrou antes do segundo painel"
                    if b"GERENCIAMENTO DE EVENTOS" in linha:
                        paineis += 1

            with ThreadPoolExecutor(max_workers=1) as executor:
                futuro = executor.submit(aguardar_painel)
                try:
                    futuro.result(timeout=15)
                finally:
                    p.kill()
        finally:
            if p.poll() is None:
                p.kill()
            p.communicate(timeout=15)
        assert "Raiz: 10" in menu("1\n0\n", True, pasta)
        # Arquivo truncado nao pode ser silenciosamente substituido.
        arquivo.write_bytes(b"ED2026_ESTADO_1\nA 10 1 1 0 Oficina\n")
        antes = arquivo.read_bytes()
        erro = subprocess.run([str(executavel.resolve()), "--interativo", "--sem-cores"],
                              cwd=pasta, input="0\n", capture_output=True, text=True, timeout=15)
        assert erro.returncode != 0 and "Arquivo preservado" in erro.stderr
        assert arquivo.read_bytes() == antes
    print("Persistencia, reabertura, fechamento forcado e isolamento do protocolo: OK")


if __name__ == "__main__":
    testar_interface(Path(sys.argv[1]))
