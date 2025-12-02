CC = gcc
CFLAGS = -std=c11 -Werror -Wextra -Wall

all: s21_cat

s21_cat:
	$(CC) $(CFLAGS) cat.c -o s21_cat

test: s21_cat
	cd tests && ./test_cat.sh

clean:
	rm -rf s21_cat
	rm -f tests/test_*.txt