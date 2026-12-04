"""Referência independente para verificar o protocolo de entrada e saída."""

import argparse
import random
import re
import subprocess
import sys
from collections import deque
from pathlib import Path

from testar_interface import testar_interface

RAIZ = Path(__file__).resolve().parent.parent
TESTES = RAIZ / "testes"
MAX_INT = 2_147_483_647
NUMERO = re.compile(r"[0-9]+\Z")


class Modelo:
    def __init__(self):
        self.atividades = {}
        self.raiz = None
        self.eventos = []
        self.saida = []

    @staticmethod
    def positivo(texto):
        if not NUMERO.fullmatch(texto):
            return None
        valor = int(texto)
        return valor if 0 < valor <= MAX_INT else None

    @staticmethod
    def nome_valido(texto):
        return 0 < len(texto.encode("utf-8")) < 100

    def registrar(self, tipo, codigo, matricula=0):
        numero = len(self.eventos) + 1
        self.eventos.append(f"EVENTO {numero} {tipo} {codigo} {matricula}")

    def inserir_no(self, codigo):
        novo = [codigo, None, None]
        if self.raiz is None:
            self.raiz = novo
            return

        atual = self.raiz
        while True:
            lado = 1 if codigo < atual[0] else 2
            if atual[lado] is None:
                atual[lado] = novo
                return
            atual = atual[lado]

    def altura(self):
        def percorrer(no):
            if no is None:
                return -1
            return 1 + max(percorrer(no[1]), percorrer(no[2]))
        return percorrer(self.raiz)

    @staticmethod
    def descrever(codigo, atividade):
        return (
            f"ATIVIDADE {codigo} {atividade['titulo']} {atividade['cap']} "
            f"{len(atividade['inscritos'])} {len(atividade['espera'])}"
        )

    def conferir_estado(self):
        for atividade in self.atividades.values():
            inscritos = atividade["inscritos"]
            espera = atividade["espera"]
            assert len(inscritos) <= atividade["cap"]
            assert len(inscritos) == len(set(inscritos))
            assert len(espera) == len(set(espera))
            assert not (set(inscritos) & set(espera))
            assert not espera or len(inscritos) == atividade["cap"]

    def comando(self, linha):
        partes = linha.split()
        if not partes:
            self.saida.append("ERRO PARAMETROS")
            return False

        cmd = partes[0]
        n = len(partes)
        sem_argumento = {"LISTAR", "ARVORE", "RELATORIO", "HISTORICO", "FIM"}
        com_atividade = {"BUSCAR", "INSCRITOS", "ESPERA"}
        com_numero = {"CANCELAR", "AUMENTAR"}

        if cmd == "CRIAR":
            codigo = self.positivo(partes[1]) if n == 4 else None
            cap = self.positivo(partes[2]) if n == 4 else None
            if codigo is None or cap is None or not self.nome_valido(partes[3]):
                self.saida.append("ERRO PARAMETROS")
            elif codigo in self.atividades:
                self.saida.append("ERRO ATIVIDADE_EXISTE")
            else:
                self.atividades[codigo] = {
                    "titulo": partes[3], "cap": cap,
                    "inscritos": [], "espera": deque()
                }
                self.inserir_no(codigo)
                self.registrar("CADASTRO", codigo)
                self.saida.append(f"OK CRIAR {codigo}")

        elif cmd == "INSCRIVER":
            codigo = self.positivo(partes[1]) if n == 4 else None
            matricula = self.positivo(partes[2]) if n == 4 else None
            if codigo is None or matricula is None or not self.nome_valido(partes[3]):
                self.saida.append("ERRO PARAMETROS")
            elif codigo not in self.atividades:
                self.saida.append("ERRO ATIVIDADE_INEXISTENTE")
            else:
                atividade = self.atividades[codigo]
                inscritos = atividade["inscritos"]
                espera = atividade["espera"]
                if matricula in inscritos or matricula in espera:
                    self.saida.append("ERRO ALUNO_DUPLICADO")
                elif len(inscritos) < atividade["cap"]:
                    inscritos.append(matricula)
                    self.registrar("INSCRICAO", codigo, matricula)
                    self.saida.append(f"OK INSCRITO {codigo} {matricula}")
                else:
                    espera.append(matricula)
                    self.registrar("ENTRADA_ESPERA", codigo, matricula)
                    self.saida.append(f"OK ESPERA {codigo} {matricula} {len(espera)}")

        elif cmd in com_numero:
            codigo = self.positivo(partes[1]) if n == 3 else None
            numero = self.positivo(partes[2]) if n == 3 else None
            if codigo is None or numero is None:
                self.saida.append("ERRO PARAMETROS")
            elif codigo not in self.atividades:
                self.saida.append("ERRO ATIVIDADE_INEXISTENTE")
            else:
                atividade = self.atividades[codigo]
                inscritos = atividade["inscritos"]
                espera = atividade["espera"]

                if cmd == "CANCELAR":
                    if numero in inscritos:
                        inscritos.remove(numero)
                        self.registrar("CANCEL_INSCRICAO", codigo, numero)
                        self.saida.append(f"OK CANCELADO_INSCRITO {codigo} {numero}")
                        if espera:
                            promovido = espera.popleft()
                            inscritos.append(promovido)
                            self.registrar("PROMOCAO", codigo, promovido)
                            self.saida.append(f"PROMOVIDO {codigo} {promovido}")
                    elif numero in espera:
                        espera.remove(numero)
                        self.registrar("CANCEL_ESPERA", codigo, numero)
                        self.saida.append(f"OK CANCELADO_ESPERA {codigo} {numero}")
                    else:
                        self.saida.append("ERRO ALUNO_NAO_ENCONTRADO")

                elif numero > MAX_INT - atividade["cap"]:
                    self.saida.append("ERRO PARAMETROS")
                else:
                    atividade["cap"] += numero
                    self.registrar("AUMENTO_CAPACIDADE", codigo)
                    k = min(len(espera), atividade["cap"] - len(inscritos))
                    self.saida.append(f"OK AUMENTAR {codigo} {atividade['cap']} {k}")
                    for _ in range(k):
                        promovido = espera.popleft()
                        inscritos.append(promovido)
                        self.registrar("PROMOCAO", codigo, promovido)
                        self.saida.append(f"PROMOVIDO {codigo} {promovido}")

        elif cmd in com_atividade:
            codigo = self.positivo(partes[1]) if n == 2 else None
            if codigo is None:
                self.saida.append("ERRO PARAMETROS")
            elif codigo not in self.atividades:
                self.saida.append("ERRO ATIVIDADE_INEXISTENTE")
            else:
                atividade = self.atividades[codigo]
                if cmd == "BUSCAR":
                    self.saida.append(self.descrever(codigo, atividade))
                else:
                    grupo = "inscritos" if cmd == "INSCRITOS" else "espera"
                    alunos = atividade[grupo]
                    matr = "".join(f" {m}" for m in alunos)
                    self.saida.append(f"{cmd} {codigo} {len(alunos)}{matr}")

        elif cmd in sem_argumento:
            if n != 1:
                self.saida.append("ERRO PARAMETROS")
            elif cmd == "FIM":
                self.saida.append("FIM")
                return True
            elif cmd == "ARVORE":
                self.saida.append(f"ARVORE {len(self.atividades)} {self.altura()}")
            elif cmd == "HISTORICO":
                self.saida.append(f"HISTORICO {len(self.eventos)}")
                self.saida.extend(self.eventos)
            elif cmd in {"LISTAR", "RELATORIO"}:
                self.saida.append(f"{cmd} {len(self.atividades)}")
                for codigo in sorted(self.atividades):
                    atividade = self.atividades[codigo]
                    if cmd == "LISTAR":
                        self.saida.append(self.descrever(codigo, atividade))
                    else:
                        self.saida.append(
                            f"RESUMO {codigo} {atividade['cap']} "
                            f"{len(atividade['inscritos'])} {len(atividade['espera'])}"
                        )
        else:
            self.saida.append("ERRO PARAMETROS")

        self.conferir_estado()
        return False

    def processar(self, linhas):
        for linha in linhas:
            if self.comando(linha):
                break
        return self.saida


def comparar(nome, esperado, obtido):
    if esperado == obtido:
        print(f"{nome}: OK")
        return
    for indice in range(max(len(esperado), len(obtido))):
        e = esperado[indice] if indice < len(esperado) else "<fim>"
        o = obtido[indice] if indice < len(obtido) else "<fim>"
        if e != o:
            raise AssertionError(f"{nome}, linha {indice + 1}: esperado {e!r}; obtido {o!r}")


def gerar_cenario():
    aleatorio = random.Random(20262)
    codigos = list(range(1, 301))
    aleatorio.shuffle(codigos)
    linhas = [
        f"CRIAR {codigo} {aleatorio.randint(1, 5)} Evento_{codigo}"
        for codigo in codigos
    ]

    for _ in range(5000):
        codigo = aleatorio.choice(codigos)
        matricula = aleatorio.randint(1, 5000)
        linhas.append(f"INSCRIVER {codigo} {matricula} Aluno_{matricula}")

    for _ in range(800):
        codigo = aleatorio.choice(codigos)
        matricula = aleatorio.randint(1, 5000)
        tipo = aleatorio.randrange(4)
        if tipo == 0:
            linhas.append(f"AUMENTAR {codigo} {aleatorio.randint(1, 8)}")
        elif tipo in (1, 2):
            linhas.append(f"CANCELAR {codigo} {matricula}")
        else:
            linhas.append(f"BUSCAR {codigo}")

    for codigo in codigos[:20]:
        linhas.extend((f"INSCRITOS {codigo}", f"ESPERA {codigo}"))
    linhas.extend(("LISTAR", "ARVORE", "RELATORIO", "HISTORICO", "FIM"))
    return linhas


def executar(executavel, linhas):
    processo = subprocess.run(
        [str(executavel.resolve())],
        input="\n".join(linhas) + "\n",
        text=True, capture_output=True, check=False, timeout=45,
    )
    if processo.returncode != 0:
        raise RuntimeError(f"Programa terminou com código {processo.returncode}:\n{processo.stderr}")
    return processo.stdout.splitlines()


def testar_limites(executavel):
    linhas = [
        "", "CRIAR   1\t2147483647 Max", "AUMENTAR 1 1", "CRIAR 2 1 Aula",
        "INSCRIVER 2 7 A", "INSCRIVER 2 8 B", "CANCELAR 2 8", "CANCELAR 2 7",
        "INSCRIVER 2 7 Novo", "INSCRIVER 1 7 Outro", "INSCRIVER 2 8 " + "a" * 100,
        "INSCRIVER 999 0 Invalido", "AUMENTAR 2 2147483648", "CRIAR 3 1 " + "x" * 3000,
        "INSCRITOS 2", "ESPERA 2", "BUSCAR 1", "HISTORICO", "FIM extra", "FIM", "LISTAR",
    ]
    entrada = "\r\n".join(linhas).encode()
    p = subprocess.run([str(executavel.resolve())], input=entrada, capture_output=True,
                       check=True, timeout=15)
    comparar("Limites, CRLF e reinscricao", Modelo().processar(linhas), p.stdout.decode().splitlines())
    for dados, esperado in [(b"ARVORE", ["ARVORE 0 -1"]),
                            (b"FIM\0extra\nARVORE", ["ERRO PARAMETROS", "ARVORE 0 -1"])]:
        p = subprocess.run([str(executavel.resolve())], input=dados, capture_output=True,
                           check=True, timeout=15)
        comparar("Fim de entrada", esperado, p.stdout.decode().splitlines())


def main():
    parser = argparse.ArgumentParser(description="Verificação do protocolo de eventos")
    parser.add_argument("--executavel", type=Path, help="Compara também a saída do programa C")
    parser.add_argument("--somente-abb", action="store_true", help="Testa apenas os comandos já integrados")
    parser.add_argument("--gerar", type=Path, help="Salva um cenário grande em arquivos .in/.out")
    args = parser.parse_args()

    for numero in range(1, 9):
        nome = f"t{numero:02d}"
        arquivo_in = TESTES / f"{nome}.in"
        arquivo_out = TESTES / f"{nome}.out"
        linhas = arquivo_in.read_text(encoding="utf-8").splitlines()
        esperado = arquivo_out.read_text(encoding="utf-8").splitlines()
        comparar(nome + " (referência)", esperado, Modelo().processar(linhas))
        if args.executavel and (not args.somente_abb or numero in (1, 6, 7, 8)):
            comparar(nome + " (C)", esperado, executar(args.executavel, linhas))

    linhas = gerar_cenario()
    esperado = Modelo().processar(linhas)
    print("Cenário grande: 300 atividades, 5000 solicitações — referência OK")

    if args.gerar:
        args.gerar.parent.mkdir(parents=True, exist_ok=True)
        args.gerar.with_suffix(".in").write_text("\n".join(linhas) + "\n", encoding="utf-8")
        args.gerar.with_suffix(".out").write_text("\n".join(esperado) + "\n", encoding="utf-8")
        print(f"Arquivos gerados: {args.gerar.with_suffix('.in')} / {args.gerar.with_suffix('.out')}")

    if args.executavel and not args.somente_abb:
        comparar("Cenário grande (C)", esperado, executar(args.executavel, linhas))
        testar_limites(args.executavel)
        testar_interface(args.executavel)


if __name__ == "__main__":
    try:
        main()
    except (AssertionError, RuntimeError) as erro:
        print(f"FALHA: {erro}", file=sys.stderr)
        sys.exit(1)
