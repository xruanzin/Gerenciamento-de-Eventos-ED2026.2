# Gerenciamento de Eventos — ED2026.2

Trabalho de Estrutura de Dados da UECE, feito em C11.

O sistema organiza atividades acadêmicas, inscrições e filas de espera usando ABB e estruturas encadeadas.

## Rodar no Windows

Com o GCC do MSYS2 UCRT64 instalado, abra o PowerShell na pasta do projeto:

```powershell
.\tools\windows.ps1
```

O script compila `bin\eventos.exe` e confere o teste `t01`. Para rodar o programa:

```powershell
Get-Content testes\t01.in | .\bin\eventos.exe
```

Depois de integrar os módulos que faltam, rode `.\tools\windows.ps1 -Todos`.

## Rodar no Linux

```bash
make clean && make
make test-abb
```

Ao final, `make test-all` deve passar nos cinco testes, pois a correção do professor usa Linux e GCC.

## Andamento

- Feito: atividade, ABB, leitura de comandos e teste `t01`.
- Falta: lista, fila, histórico e integração das operações de inscrição, cancelamento e promoção.

A divisão está em [docs/divisao-de-tarefas.md](docs/divisao-de-tarefas.md).

Antes de entregar: preencher `manifesto.json`, concluir `relatorio.pdf` e organizar a pasta como `ED2026_2_EQXX` (com o número da equipe).

## Revisão da ABB

Além do `t01`, os testes `t06` a `t08` conferem árvore desbalanceada, entradas inválidas, linhas muito longas e arquivo sem quebra de linha no final. Também há um teste de 300 atividades.
