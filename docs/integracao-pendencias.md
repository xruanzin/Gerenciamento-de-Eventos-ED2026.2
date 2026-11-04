# Integração

O fluxo dos comandos está em `integracao/main_integrado.c`. Faltam os TADs de lista, fila e histórico para executar essa versão do programa.

Casos importantes:
- Cadastro registra `CADASTRO`.
- A matrícula não pode aparecer na lista e na fila da mesma atividade.
- Cancelar uma inscrição libera vaga e promove o primeiro da fila.
- Cancelar uma reserva não gera promoção.
- Aumento de capacidade promove o máximo possível em ordem FIFO.
- Cada promoção gera seu próprio evento.
- Consultas preservam a ordem das estruturas.
- Operações inválidas não alteram o estado.
