# Requisitos do trabalho — Estrutura de Dados 2026.2

**Entrega:** 06/12/2026, 23h59, via Google Classroom. Arquivo `ED2026_2_EQXX.zip` ou `.rar`, com a pasta-raiz `ED2026_2_EQXX`. Uma pessoa envia.

## Programa em C11
- [x] TADs separados em arquivos `.h` e `.c`.
- [x] ABB: inserção, busca, percurso em ordem, contagem, altura e destruição.
- [x] Lista simplesmente encadeada de inscritos, com início e fim.
- [x] Fila encadeada FIFO, com início e fim.
- [x] Cancelamento por matrícula em qualquer posição.
- [x] Promoções automáticas após cancelamento e aumento de capacidade.
- [x] Histórico encadeado, sequencial, com sete tipos de evento.
- [x] Comandos e respostas no protocolo definido pelo enunciado.
- [x] Cinco pares de testes (`t01`–`t05`) e testes adicionais.
- [x] Memória dinâmica e liberação ao finalizar.
- [x] Capacidade para pelo menos 300 atividades e 5.000 solicitações.
- [ ] Revalidar resultados após qualquer alteração no código.

## Entrega e documentação
- [x] Makefile com `make` e `make clean`, produzindo `bin/eventos`.
- [x] README e manifesto em JSON na estrutura exigida.
- [ ] Substituir os dados de exemplo no `manifesto.json`: número da equipe, nomes, matrículas e participação (total 100%).
- [ ] Concluir `relatorio.pdf` (4–8 páginas, sem contar capa/anexos).
- [ ] Incluir arquitetura, diagramas/trechos, fluxos, invariantes, complexidades, tabela de testes e limitações no relatório.
- [ ] Registrar contribuições reais e declarar uso de IA com dois exemplos.
- [ ] Montar o ZIP ou RAR final contendo uma única pasta-raiz `ED2026_2_EQXX`.
- [ ] Conferir o pacote em Linux com `make clean && make` e executar `t01`–`t05`.

O professor não exige apresentação oral. O programa não deve imprimir menus nem mensagens adicionais no stdout.
