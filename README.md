# Inscrições em eventos acadêmicos

Projeto em C11 da disciplina de Estrutura de Dados da UECE (2026.2).

Cada atividade tem um número de vagas. Quando as vagas acabam, os próximos estudantes entram na fila de espera. Se alguém cancela uma inscrição, a vaga passa para o primeiro da fila. Aumentar a capacidade pode promover vários estudantes de uma vez, na ordem de chegada.

Uma árvore binária de busca organiza as atividades por código. Cada atividade mantém uma lista encadeada de inscritos e sua própria fila de espera. O histórico registra os cadastros, as inscrições, os cancelamentos e as promoções.

## Compilação

No Linux, execute estes comandos na pasta do Makefile:

```sh
make
./bin/eventos
```

No Windows, com o GCC do MSYS2 UCRT64, use o script PowerShell nas versões que incluem `tools/windows.ps1`:

```powershell
.\tools\windows.ps1
.\bin\eventos.exe
```

## Exemplo de uso

O programa lê um comando por linha. Neste exemplo, Ana ocupa a única vaga da oficina e Bruno entra na espera:

```text
CRIAR 10 1 Oficina
INSCRIVER 10 101 Ana
INSCRIVER 10 102 Bruno
ESPERA 10
FIM
```

A consulta devolve `ESPERA 10 1 102`: a atividade 10 tem uma pessoa na fila, de matrícula 102.
