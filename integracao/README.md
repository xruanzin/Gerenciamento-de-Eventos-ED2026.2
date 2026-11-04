# Integração dos comandos

`main_integrado.c` reúne as regras de inscrição, cancelamento, aumento de capacidade e consultas. O arquivo está separado de `src/main.c` porque as implementações de lista, fila e histórico ainda não foram concluídas.

A interface segue os protótipos de `src/lista.h`, `src/fila.h` e `src/historico.h`. A integração será validada pelos testes `t01`–`t05`, incluindo ordem FIFO e histórico de eventos.

O teste `testes/test_tads.c` cobre inserções e remoções nas extremidades e no meio das estruturas. Por enquanto, a automação verifica apenas a sintaxe do código integrado.

**Teste dos TADs no Windows (GCC/MSYS2 UCRT64):**

```powershell
& "C:\msys64\ucrt64\bin\gcc.exe" -std=c11 -Wall -Wextra -Wpedantic testes\test_tads.c src\lista.c src\fila.c src\historico.c -o bin\test_tads.exe
.\bin\test_tads.exe
```
