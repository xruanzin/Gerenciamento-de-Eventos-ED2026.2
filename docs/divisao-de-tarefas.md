# Divisao de tarefas — equipe com 2 pessoas

## Parte inicial: integrante 1 (hoje)
- [x] TAD Atividade: dados, inicializacao e limpeza
- [x] TAD ABB: inserir, buscar, percurso em ordem, contar, altura e liberar
- [x] Leitura de comandos e validacao dos parametros basicos
- [x] Teste t01 de ABB e protocolo de consulta
- [x] Makefile e CI (compilacao e teste t01)

## Parte inicial: integrante 2 (amanha)
- [ ] Lista simplesmente encadeada: busca, insercao no fim, remocao por matricula
- [ ] Fila FIFO encadeada: inserir, remover inicio, consultar primeiro, cancelar em qualquer posicao
- [ ] Historico encadeado: registrar os sete eventos e imprimir na ordem cronologica
- [ ] Testar e corrigir t02 e as estruturas envolvidas em t03

## Integracao conjunta
- [ ] Substituir os TODOs de src/main.c pelas regras completas de inscricao,
  cancelamento, promocoes, aumento de capacidade, consultas e historico
- [ ] Garantir que toda operacao valida registre eventos (inclusive CADASTRO)
- [ ] Passar nos cinco testes: make test-all
- [ ] Testar memoria, casos invalidos, 300 atividades e 5.000 solicitacoes
- [ ] Elaborar relatorio.pdf de 4 a 8 paginas (sem capa e anexos)
- [ ] Preencher manifesto.json com dados e participacao reais (soma 100%)
- [ ] Empacotar pasta ED2026_2_EQXX e enviar no Classroom ate 06/12/2026

## Guia de trabalho no GitHub
1. Integrante 1 pode continuar em branch dev-abb, integrante 2 em dev-listas.
2. Antes de mexer em arquivos compartilhados, combinar interfaces em src/*.h.
3. Abrir pull request ao concluir um modulo; revisar, testar e integrar.
4. Nao considerar o projeto concluido ate passar em make test-all.

Os percentuais 50/50 atuais sao apenas preenchimento inicial, nao
representam necessariamente contribuicao realizada. Ajustar no final.
