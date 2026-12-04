# Gerenciamento de Eventos — ED 2026.2

Sistema de inscrições em atividades acadêmicas da UECE, em C11. Cada atividade ocupa um nó de uma árvore binária de busca e mantém uma lista de inscritos e uma fila de espera. Cancelar um inscrito libera uma vaga para o primeiro da fila. Aumentar a capacidade pode promover vários estudantes. O histórico global conserva a sequência dessas operações.

## Linux

```sh
make clean
make
./bin/eventos < testes/t01.in
./bin/eventos --interativo
./bin/eventos --interativo --debug
```

Sem argumentos, o programa lê um comando por linha até `FIM` ou EOF. Títulos e nomes ocupam uma palavra de até 99 bytes. Use sublinhados entre palavras. O leitor aceita até 2.047 bytes por linha, além da quebra LF. Uma linha inválida produz `ERRO PARAMETROS`.

O menu normal mostra a ocupação e as operações do evento. Com `--interativo --debug`, o programa abre o menu de depuração, com opções para examinar a ABB, a lista de inscritos, a fila FIFO e o histórico. A opção [5] Executar comando usa o mesmo protocolo do modo oficial e mantém os dados na sessão. `FIM` ou EOF encerra o programa. As inspeções não alteram os dados nem registram eventos. Use `--sem-cores` junto de `--interativo` para desativar as cores em ambos os menus. A remoção exige confirmação e atividade vazia. Cadastrar novamente o mesmo código cria uma atividade vazia. Os eventos antigos continuam no histórico, separados pelo evento de remoção e pelo novo cadastro.

## Windows

Com GCC do MSYS2 UCRT64 e Windows PowerShell 5.1, compile e crie os atalhos locais na raiz do projeto:

```powershell
powershell.exe -NoProfile -ExecutionPolicy Bypass -File .\tools\windows.ps1 -Atalhos
```

Abra `Abrir menu.lnk` ou `Abrir debug.lnk` com um duplo clique. Ambos apontam diretamente para `bin\eventos.exe`, com os argumentos do modo escolhido. Não compilam nem executam scripts ou testes ao abrir. Repita o comando após alterações no código ou mudança de pasta. Os atalhos são locais e não são versionados.

Para executar pelo terminal, use na raiz do projeto:

```powershell
.\tools\windows.ps1
.\tools\windows.ps1 -Demo
.\tools\windows.ps1 -Interativo
.\tools\windows.ps1 -Interativo -Depurar
.\bin\eventos.exe --interativo --debug
.\bin\eventos.exe --interativo --sem-cores
```

O primeiro comando compila e executa os testes. A comparação com o modelo também requer Python 3. A opção `-Demo` exibe o caso integrado t05. A opção `-Interativo` compila e abre o menu normal diretamente; combine com `-Depurar` para abrir o menu de depuração.

### Exemplo de depuração

Na opção [5], execute `CRIAR 10 1 Oficina`, `INSCRIVER 10 101 Ana` e `INSCRIVER 10 102 Bruno` (um comando por vez). Examine a fila pela opção [3], código 10. Execute `CANCELAR 10 101` e examine a lista [2] e a fila [3]. Bruno deve estar inscrito e a fila vazia. O histórico [4] mostra `CANCEL_INSCRICAO` antes de `PROMOCAO`.

## Verificação

| Comando no Linux | Cobertura |
| --- | --- |
| `make test` ou `make test-all` | Oito pares de entrada/saída e TADs |
| `make test-tads`, `make test-abb` | Lista, fila e histórico ou operações da ABB |
| `make check` | Testes acima, modelo Python, 300 atividades, 5.000 solicitações e menu |
| `make debug` | Compilação com símbolos e invariantes em `bin/debug`; pares de teste e menu |
| `make sanitize` | ASan, UBSan, verificação de vazamentos e simulação de falhas de alocação em `bin/sanitize` |

Os comandos de verificação completa usam Python 3. O teste de falhas usa o linker GNU no Linux.

## Arquivos

- `src/abb.*`, `atividade.*`, `lista.*`, `fila.*`, `historico.*` — estruturas encadeadas.
- `src/sistema.*` — cadastro, inscrição, cancelamento, promoção e remoção.
- `src/main.c`, `protocolo.*`, `entrada.*`, `interface.*` — protocolo, leitura e menu. As verificações de depuração estão em `verificar.*`.
- `testes/` e `tools/` — exemplos de protocolo, testes dos TADs, modelo Python e script de Windows.
- O pacote acadêmico de revisão inclui o PDF e o fonte editável do relatório.

Os dados duram uma sessão. A ABB preserva a ordem de inserção. Entradas ordenadas podem produzir altura linear, e os percursos recursivos usam a pilha proporcionalmente à altura. Os testes cobrem uma cadeia com 300 atividades.

## Entrega

Preencher o número oficial da equipe, as matrículas e a participação acordada no manifesto e no relatório. A tabela de participação distingue responsabilidades combinadas de atividades já concluídas. O manifesto público serve de modelo. Os zeros indicam percentuais pendentes de declaração. O pacote exige uma única pasta-raiz com o número oficial da equipe.
