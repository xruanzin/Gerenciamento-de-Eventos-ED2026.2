# Gerenciamento de Eventos — ED2026.2

Sistema de inscrições em eventos acadêmicos desenvolvido em C11 para a disciplina de Estrutura de Dados da UECE.

As atividades são armazenadas em uma árvore binária de busca (ABB). Cada uma mantém sua lista de inscritos e fila de espera FIFO. O histórico registra as operações em ordem cronológica.

## Windows

Com o GCC do MSYS2 UCRT64, no PowerShell:

```powershell
.\tools\windows.ps1
```

Para ver um caso completo, com inscrições, cancelamentos, promoções e histórico:

```powershell
.\tools\windows.ps1 -Demo
```

Executável: `bin\eventos.exe`.

## Linux

```bash
make clean
make
make check
./bin/eventos < testes/t05.in
```

O `make check` executa os testes de estrutura, compara as saídas esperadas e confere um cenário gerado com 300 atividades e 5.000 solicitações de inscrição.

## Organização

- `src/`: TADs de atividade, ABB, lista, fila e histórico; processamento dos comandos.
- `testes/`: cinco casos exigidos (`t01`–`t05`), testes adicionais e testes dos TADs.
- `tools/`: compilação no Windows e validação independente do protocolo.
- `docs/`: requisitos e documentação técnica.

O programa lê comandos pela entrada padrão e escreve somente as respostas do protocolo.

A entrega deve conter a pasta `ED2026_2_EQXX`, com o número oficial da equipe, o `manifesto.json` preenchido e o `relatorio.pdf`. Consulte [requisitos](docs/requisitos.md).
