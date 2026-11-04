CC ?= gcc
CFLAGS ?= -std=c11 -Wall -Wextra -Wpedantic -O2
SRC := $(wildcard src/*.c)
TARGET := bin/eventos
STRESS_TARGET := bin/test_abb_stress
STRESS_SRC := testes/test_abb_stress.c src/abb.c src/atividade.c src/lista.c src/fila.c
TADS_TARGET := bin/test_tads
TADS_SRC := testes/test_tads.c src/lista.c src/fila.c src/historico.c

.PHONY: all clean test test-abb test-tads test-all check

all: $(TARGET)

$(TARGET): $(SRC) $(wildcard src/*.h)
	mkdir -p bin
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

$(STRESS_TARGET): $(STRESS_SRC) $(wildcard src/*.h)
	mkdir -p bin
	$(CC) $(CFLAGS) $(STRESS_SRC) -o $(STRESS_TARGET)

$(TADS_TARGET): $(TADS_SRC) $(wildcard src/*.h)
	mkdir -p bin
	$(CC) $(CFLAGS) $(TADS_SRC) -o $(TADS_TARGET)

clean:
	rm -f $(TARGET) $(STRESS_TARGET) $(TADS_TARGET)
	rmdir bin 2>/dev/null || true

test: test-all

test-abb: $(TARGET) $(STRESS_TARGET)
	@set -e; for t in t01 t06 t07 t08; do \
		./$(TARGET) < testes/$$t.in > bin/resultado-$$t.out; \
		diff -u testes/$$t.out bin/resultado-$$t.out; \
		echo "$$t: OK"; \
	done
	@./$(STRESS_TARGET)

test-tads: $(TADS_TARGET)
	@./$(TADS_TARGET)

test-all: $(TARGET) $(TADS_TARGET)
	@set -e; for t in t01 t02 t03 t04 t05 t06 t07 t08; do \
		./$(TARGET) < testes/$$t.in > bin/resultado-$$t.out; \
		diff -u testes/$$t.out bin/resultado-$$t.out; \
		echo "$$t: OK"; \
	done
	@./$(TADS_TARGET)

check: test-all test-abb
	@python3 tools/testar_cenarios.py --executavel ./bin/eventos
