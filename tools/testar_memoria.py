"""Falha em cada malloc do cenário, até a primeira execução completa."""
import os
import subprocess
import sys

entrada = """CRIAR 10 1 Lab
INSCRIVER 10 1 A
INSCRIVER 10 2 B
INSCRIVER 10 3 C
INSCRIVER 10 4 D
CANCELAR 10 3
CANCELAR 10 1
AUMENTAR 10 2
FIM
"""
for indice in range(1, 100):
    env = dict(os.environ, ED_FALHAR_EM=str(indice))
    p = subprocess.run([sys.argv[1]], input=entrada, text=True, capture_output=True,
                       env=env, timeout=10)
    if p.returncode == 0:
        assert p.stdout.endswith("FIM\n") and not p.stderr
        assert indice > 1
        print(f"Falha em {indice - 1} alocacoes consecutivas: encerramento e saldo OK")
        break
    assert p.returncode == 1 and p.stderr == "Falha de memoria.\n", (indice, p.stderr)
    assert "FIM" not in p.stdout and "Falha" not in p.stdout
else:
    raise AssertionError("O cenario nao terminou")
