# Organização dos módulos

| Área | Arquivos | Verificação |
| --- | --- | --- |
| Atividades e ABB | `atividade.c`, `abb.c` | `test_abb_stress.c`, `t01`, `t06`–`t08` |
| Lista de inscritos | `lista.c` | `test_tads.c`, `t02`, `t03` |
| Fila de espera | `fila.c` | `test_tads.c`, `t02`–`t04` |
| Histórico | `historico.c` | `test_tads.c`, `t05` |
| Integração | `sistema.c`, `main.c` | `t01`–`t05`, cenário de carga |

Os módulos têm interfaces independentes em `.h`, permitindo revisão e melhoria separadas.

A distribuição de participação no relatório será baseada nas contribuições efetivas de cada integrante.
