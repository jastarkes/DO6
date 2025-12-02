CC = gcc
CFLAGS = -std=c11 -Werror -Wextra -Wall

all: s21_grep

s21_grep:
	$(CC) $(CFLAGS) grep.c -o s21_grep

test: s21_grep
	cd tests && ./test_grep.sh

clean:
	rm -rf s21_grep
	rm -f tests/test_*.txt
