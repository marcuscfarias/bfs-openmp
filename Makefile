# Compilador e flags: padrão C11 com os avisos mais comuns ligados.
# -gdwarf-4 e -fno-omit-frame-pointer deixam o VTune mapear o tempo para
# linhas do código e montar a pilha de chamadas; não mudam a otimização (-O2).
# DWARF 4 (e não o -g puro, que no gcc 12+ gera DWARF 5) porque o VTune
# 2021.1.1 da hype não lê DWARF 5 e mostraria "[Unknown source file]".
CC     = gcc
CFLAGS = -std=c11 -Wall -Wextra -O2 -gdwarf-4 -fno-omit-frame-pointer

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
