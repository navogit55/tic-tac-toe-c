CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -Wpedantic -O2

.PHONY: all clean

all: ttt

ttt: tic_tac_toe.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f ttt *.o history.txt
