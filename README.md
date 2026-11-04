# Gerenciamento de Eventos — ED2026.2

Sistema de inscrições em eventos acadêmicos, desenvolvido em C11 para a disciplina de Estrutura de Dados da UECE.

As atividades são organizadas em uma árvore binária de busca. Cada atividade possui uma lista de inscritos e uma fila de espera FIFO. As operações ficam registradas em um histórico encadeado.

## Compilação e testes

**Windows — PowerShell (GCC/MSYS2 UCRT64)**

```powershell
.\tools\windows.ps1
```

**Linux — GCC**

```bash
make clean
make
make test-abb
```

O executável é gerado em `bin/eventos.exe` no Windows e `bin/eventos` no Linux. O programa lê comandos pela entrada padrão, sem menus.

## Estado do projeto

A ABB, o cadastro de atividades e as consultas básicas estão funcionando. Os testes `t01` e `t06`–`t08` cobrem inserção, busca, ordenação, altura e casos inválidos, além de um teste de estresse com 300 atividades.

Lista, fila e histórico ainda estão em desenvolvimento. A integração dos comandos de inscrição, cancelamento e aumento de capacidade está no PR #3.

Os cinco testes obrigatórios (`t01`–`t05`) precisam passar antes da entrega. A pasta final deve seguir o padrão `ED2026_2_EQXX`.
