CC = gcc
CFLAGS ?= -std=c11 -Wall -Wextra -Wpedantic -O2
BIN ?= bin
SRC := $(wildcard src/*.c)
HEADERS := $(wildcard src/*.h)
TARGET := $(BIN)/eventos
STRESS_TARGET := $(BIN)/test_abb_stress
STRESS_SRC := testes/test_abb_stress.c src/abb.c src/atividade.c src/lista.c src/fila.c
TADS_TARGET := $(BIN)/test_tads
TADS_SRC := testes/test_tads.c src/lista.c src/fila.c src/historico.c
DEBUG_FLAGS := -std=c11 -Wall -Wextra -Wpedantic -O0 -g
ASAN_OPTIONS ?= detect_leaks=1
SAN_FLAGS := -std=c11 -Wall -Wextra -Wpedantic -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer -fno-sanitize-recover=all

.PHONY: all clean test test-abb test-tads test-all check debug sanitize

all: $(TARGET)

$(TARGET): $(SRC) $(HEADERS)
	mkdir -p $(BIN)
	$(CC) $(CFLAGS) $(SRC) -o $@

$(STRESS_TARGET): $(STRESS_SRC) $(HEADERS)
	mkdir -p $(BIN)
	$(CC) $(CFLAGS) $(STRESS_SRC) -o $@

$(TADS_TARGET): $(TADS_SRC) $(HEADERS)
	mkdir -p $(BIN)
	$(CC) $(CFLAGS) $(TADS_SRC) -o $@

clean:
	rm -f bin/eventos bin/test_abb_stress bin/test_tads bin/*.exe bin/resultado-t*.out bin/t*.resultado.out bin/t05.demo.out
	rm -rf bin/debug bin/sanitize
	@rmdir bin 2>/dev/null || true

test: test-all

test-abb: $(TARGET) $(STRESS_TARGET)
	@set -e; for t in t01 t06 t07 t08; do \
		./$(TARGET) < testes/$$t.in > $(BIN)/resultado-$$t-abb.out; \
		diff -u testes/$$t.out $(BIN)/resultado-$$t-abb.out; \
		echo "$$t: OK"; \
	done
	@./$(STRESS_TARGET)

test-tads: $(TADS_TARGET)
	@./$(TADS_TARGET)

test-all: $(TARGET) test-tads
	@set -e; for t in t01 t02 t03 t04 t05 t06 t07 t08; do \
		./$(TARGET) < testes/$$t.in > $(BIN)/resultado-$$t.out; \
		diff -u testes/$$t.out $(BIN)/resultado-$$t.out; \
		echo "$$t: OK"; \
	done

check: test-all test-abb
	@python3 tools/testar_cenarios.py --executavel ./$(TARGET)

debug:
	$(MAKE) BIN=bin/debug CFLAGS="$(DEBUG_FLAGS) -DVERIFICAR_ESTRUTURAS" all test-all
	python3 tools/testar_interface.py ./bin/debug/eventos

sanitize:
	ASAN_OPTIONS="$(ASAN_OPTIONS)" $(MAKE) BIN=bin/sanitize CFLAGS="$(SAN_FLAGS)" check
	$(CC) $(SAN_FLAGS) $(SRC) testes/falha_malloc.c -Wl,--wrap=malloc,--wrap=free -o bin/sanitize/test_falhas
	ASAN_OPTIONS="$(ASAN_OPTIONS)" python3 tools/testar_memoria.py ./bin/sanitize/test_falhas
