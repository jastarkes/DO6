#ifndef GREP_H
#define GREP_H

#include <getopt.h>
#include <regex.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define BUFFER_SIZE 4096

typedef struct {
  int e, i, v, c, l, n, h, s, f, o;
} flags;

int process_file(const char *filename, const char *pattern, flags f,
                 int file_count);
int parse_func(int argc, char *argv[], flags *f, char **pattern);
int process_file_stage_2(int argc, char *argv[], int optind, char *pattern,
                         flags f);

FILE *open_file(const char *filename, flags f);
char *read_file(const char *filename, int silent);

int regex_func(regex_t *regex, const char *pattern, flags f);

void print_origin(const char *filename, int line_number, flags f,
                  int file_count);
void process_option(regex_t *regex, const char *line, const char *filename,
                    int line_number, flags f, int file_count);
void print_results(const char *filename, int match_count, int file_has_match,
                   flags f, int file_count);

#endif