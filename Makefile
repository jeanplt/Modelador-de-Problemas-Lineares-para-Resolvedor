# Makefile

CFLAGS = -Wall -Wextra -std=c11 -O2 # flags de compilação

CC = gcc

# arquivos-objeto
objects = Entry_lp_solve.o Main.o

# regra padrão
all: comprimidos

Entry_lp_solve.o: Entry_lp_solve.c Entry_lp_solve.h

Main.o: Main.c Entry_lp_solve.h

# executável
comprimidos: $(objects)
	$(CC) $(CFLAGS) -o $@ $(objects)

# limpeza
clean:
	rm -f *.o comprimidos Entry_for_solver.txt

.PHONY: all clean