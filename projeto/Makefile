# Makefile para o Sistema Universal de Paciencias
# Lab de Informatica II / Programacao II

CC      = gcc
CFLAGS  = -Wall -Wextra -Wno-unused-parameter -std=c99 -O2
TARGET  = paciencia

SRCS = carta.c baralho.c regras.c dsl.c pilha.c undo.c saveload.c \
       interface.c jogoGolf.c jogoSSimon.c motor.c main.c

OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Verificar limites do enunciado (complexidade <= 10, statements <= 15)
check:
	@echo "=== Funcoes acima dos limites do enunciado ==="
	@pmccabe -v $(SRCS) 2>/dev/null | awk 'NR<=6 || $$1>10 || $$3>15'
	@echo "=== goto / break / continue ==="
	@! grep -nE '\b(goto|break|continue)\b' $(SRCS) *.h && echo "(nenhum)"

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean check
