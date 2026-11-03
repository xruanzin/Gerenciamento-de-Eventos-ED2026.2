CC ?= gcc
CFLAGS ?= -std=c11 -Wall -Wextra -Wpedantic -O2
SRC := $(wildcard src/*.c)
TARGET := bin/eventos

.PHONY: all clean test test-abb test-all

all: $(TARGET)

$(TARGET): $(SRC) $(wildcard src/*.h)
	mkdir -p bin
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)
	rmdir bin 2>/dev/null || true

test: test-abb

test-abb: $(TARGET)
	@./$(TARGET) < testes/t01.in > bin/resultado-t01.out
	@diff -u testes/t01.out bin/resultado-t01.out
	@echo "t01: OK (ABB e comandos basicos)"

test-all: $(TARGET)
	@set -e; for t in t01 t02 t03 t04 t05; do \
		./$(TARGET) < testes/$$t.in > bin/resultado-$$t.out; \
		diff -u testes/$$t.out bin/resultado-$$t.out; \
		echo "$$t: OK"; \
	done
