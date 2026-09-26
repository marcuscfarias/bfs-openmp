# Compilador e flags: padrão C11 com os avisos mais comuns ligados.
CC     = gcc
CFLAGS = -std=c11 -Wall -Wextra -O2

# Todos os .c e .h da pasta src/.
SRCS = $(wildcard src/*.c)
HDRS = $(wildcard src/*.h)

# Nome do executável; no Windows o gcc acrescenta .exe, e o make precisa
# saber o nome exato para não recompilar à toa.
TARGET = bfs
ifeq ($(OS),Windows_NT)
    TARGET := $(TARGET).exe
endif

# Alvos que não são arquivos.
.PHONY: all run clean

all: $(TARGET)

# Compila tudo de uma vez; recompila se qualquer .c ou .h mudar.
$(TARGET): $(SRCS) $(HDRS)
	$(CC) $(CFLAGS) -o $@ $(SRCS)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)
