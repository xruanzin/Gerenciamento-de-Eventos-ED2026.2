# Integração dos comandos

Esta pasta guarda a versão preparada de `main.c`. Ainda não substitui o programa principal.

Ela conecta os TADs de lista, fila e histórico aos comandos de inscrição, cancelamento, aumento de vagas e consultas. A ABB continua a mesma.

## Quando os TADs estiverem prontos

1. Conferir os retornos das funções em `src/lista.h`, `src/fila.h` e `src/historico.h`.
2. Substituir os dois includes `../src/` por `""` e copiar o conteúdo de `main_integrado.c` para `src/main.c`.
3. Compilar no Windows e rodar `./tools/windows.ps1 -Todos`.
4. Conferir a ordem dos eventos em `testes/t05.out` e executar `make test-all` no Linux.

Até essa integração, não é correto dizer que inscrição, cancelamento e histórico estão concluídos. O código desta pasta já passa na verificação de sintaxe, mas precisa ser testado com os TADs reais.
