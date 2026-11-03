# Gerenciamento de Eventos Acadêmicos — ED2026.2

Trabalho prático de Estrutura de Dados (UECE), desenvolvido em C11. O objetivo é criar um sistema de inscrições em eventos com árvore binária de busca, lista de inscritos, fila de espera FIFO e histórico encadeado.

**Status:** desenvolvimento em andamento. A implementação inicial cobre Atividade, ABB, leitura de comandos e testes da ABB. Lista, fila, histórico e regras integradas serão concluídos na etapa seguinte.

## Compilação

```bash
make clean
make
./bin/eventos < testes/t01.in
make test-abb
```

Os testes `t02` a `t05` estão preparados para a integração e ainda não fazem parte do teste básico. Antes da entrega, executar `make test-all`.

## Equipe e entrega

Repositório de trabalho compartilhado por duas pessoas. O número da equipe, os integrantes e os percentuais reais de contribuição devem ser preenchidos em `manifesto.json` e no relatório. Para a entrega, empacotar o projeto numa pasta `ED2026_2_EQXX`, substituindo `XX` pelo número oficial da equipe, e incluir `relatorio.pdf`.

Consulte `docs/divisao-de-tarefas.md` e `docs/relatorio-roteiro.md` antes de modificar os módulos.
