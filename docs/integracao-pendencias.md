# Pontos para conferir na integração

- Toda atividade cadastrada deve gerar `CADASTRO` no histórico.
- Duplicidade de matrícula: procurar na lista **e** na fila antes de inserir.
- Cancelamento de inscrito: remover da lista e promover o primeiro da fila, se houver.
- Cancelamento na espera: retirar só aquele aluno, sem promoção.
- Aumento de capacidade: promover vários, sem alterar a ordem FIFO.
- Cada promoção precisa de evento separado, na sequência correta.
- `INSCRITOS` e `ESPERA` devem mostrar as matrículas na ordem da estrutura.
- Operações rejeitadas não mudam contadores nem histórico.

O próximo passo é implementar os métodos pendentes em `src/lista.c`, `src/fila.c` e `src/historico.c`. Depois, usar o arquivo `integracao/main_integrado.c`.
