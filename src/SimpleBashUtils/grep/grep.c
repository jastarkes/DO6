#include "grep.h"

int main(int argc, char *argv[]) {
  flags f = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
  char *pattern = NULL;
  int exit_code = 0;

  exit_code = parse_func(argc, argv, &f, &pattern);

  if (exit_code == 0) {
    if (!pattern && optind >= argc) {
      fprintf(stderr, "Error\n");
      exit_code = 1;
    } else {
      if (!pattern) {
        pattern = argv[optind++];
      }

      exit_code = process_file_stage_2(argc, argv, optind, pattern, f);

      if (f.f) {
        free(pattern);
      }
    }
  }

  return exit_code;
}

int parse_func(int argc, char *argv[], flags *f, char **pattern) {
  int opt;
  int error_code = 0;

  while ((opt = getopt(argc, argv, "e:ivclnhsf:o")) != -1 && error_code == 0) {
    switch (opt) {
      case 'e':
        f->e = 1;
        *pattern = optarg;
        break;
      case 'i':
        f->i = 1;
        break;
      case 'v':
        f->v = 1;
        break;
      case 'c':
        f->c = 1;
        break;
      case 'l':
        f->l = 1;
        break;
      case 'n':
        f->n = 1;
        break;
      case 'h':
        f->h = 1;
        break;
      case 's':
        f->s = 1;
        break;
      case 'f':
        f->f = 1;
        *pattern = read_file(optarg, f->s);
        if (!*pattern) {
          error_code = 2;
        }
        break;
      case 'o':
        f->o = 1;
        break;
      default:
        fprintf(stderr, "Error, usage: %s [-eivclnhsfo] [pattern] [file...]\n",
                argv[0]);
        error_code = 2;
    }
  }

  return error_code;
}

char *read_file(const char *filename, int silent) {
  FILE *file = NULL;
  char *patterns = NULL;
  char *buffer = NULL;
  size_t total_size = 0;
  size_t allocated = 256;
  size_t buffer_size = 1024;

  file = fopen(filename, "r");
  if (file) {
    patterns = malloc(allocated);
    if (patterns) {
      patterns[0] = '\0';

      buffer = malloc(buffer_size);
      if (buffer) {
        char *line_end;
        size_t bytes_read;

        while (fgets(buffer, buffer_size, file)) {
          line_end = strchr(buffer, '\n');
          if (line_end) *line_end = '\0';

          bytes_read = strlen(buffer);

          size_t needed_size = total_size + bytes_read + 2;
          if (needed_size > allocated) {
            allocated = needed_size * 2;
            char *new_patterns = realloc(patterns, allocated);
            if (!new_patterns) {
              free(patterns);
              patterns = NULL;
              break;
            }
            patterns = new_patterns;
          }

          if (total_size > 0) {
            patterns[total_size++] = '|';
          }

          strcpy(patterns + total_size, buffer);
          total_size += bytes_read;
        }

        free(buffer);
      } else {
        free(patterns);
        patterns = NULL;
      }
    }

    fclose(file);
  } else if (!silent) {
    fprintf(stderr, "%s: no file\n", filename);
  }

  return patterns;
}

int process_file_stage_2(int argc, char *argv[], int optind, char *pattern,
                         flags f) {
  int file_count = argc - optind;
  int exit_code = 0;
  int has_file_error = 0;
  int has_matches = 0;

  if (file_count == 0) {
    int result = process_file("-", pattern, f, 1);
    if (result > 0) has_matches = 1;
  } else {
    for (int i = optind; i < argc; i++) {
      if (strcmp(argv[i], "-") == 0) {
        int result = process_file(argv[i], pattern, f, file_count);
        if (result > 0) has_matches = 1;
      } else {
        int result = process_file(argv[i], pattern, f, file_count);
        if (result == -1) {
          has_file_error = 1;
        } else if (result > 0) {
          has_matches = 1;
        }
      }
    }
  }

  if (has_file_error) {
    exit_code = 2;
  } else if (!has_matches) {
    exit_code = 1;
  }

  return exit_code;
}

int process_file(const char *filename, const char *pattern, flags f,
                 int file_count) {
  FILE *file = NULL;
  regex_t regex;
  int result = 0;
  int regex_compiled = 0;
  char buffer[BUFFER_SIZE];
  int line_number = 0;
  int match_count = 0;
  int file_has_match = 0;

  file = open_file(filename, f);
  if (file) {
    if (regex_func(&regex, pattern, f) == 0) {
      regex_compiled = 1;

      while (fgets(buffer, BUFFER_SIZE, file)) {
        line_number++;

        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
          buffer[len - 1] = '\0';
          len--;
        }

        int match = (regexec(&regex, buffer, 0, NULL, 0) == 0);
        if (f.v) match = !match;

        if (match) {
          match_count++;
          file_has_match = 1;

          if (!f.l && !f.c) {
            if (f.o && !f.v) {
              process_option(&regex, buffer, filename, line_number, f,
                             file_count);
            } else {
              print_origin(filename, line_number, f, file_count);
              printf("%s\n", buffer);
            }
          }
        }
      }

      print_results(filename, match_count, file_has_match, f, file_count);
      result = match_count;
    } else {
      result = -1;
    }
  } else {
    result = -1;
  }

  if (regex_compiled) {
    regfree(&regex);
  }

  if (file != stdin && file != NULL) {
    fclose(file);
  }

  return result;
}

FILE *open_file(const char *filename, flags f) {
  FILE *file;
  if (strcmp(filename, "-") == 0) {
    file = stdin;
  } else {
    file = fopen(filename, "r");
    if (!file && !f.s) {
      fprintf(stderr, "grep: %s: No file\n", filename);
    }
  }
  return file;
}

int regex_func(regex_t *regex, const char *pattern, flags f) {
  int regex_flags = REG_EXTENDED;
  if (f.i) regex_flags |= REG_ICASE;

  int regex_result = regcomp(regex, pattern, regex_flags);
  if (regex_result != 0 && !f.s) {
    char error_buffer[BUFFER_SIZE];
    regerror(regex_result, regex, error_buffer, BUFFER_SIZE);
    fprintf(stderr, "Error: %s\n", error_buffer);
  }
  return regex_result;
}

void process_option(regex_t *regex, const char *line, const char *filename,
                    int line_number, flags f, int file_count) {
  regmatch_t pmatch;
  const char *current_pos = line;

  while (regexec(regex, current_pos, 1, &pmatch, 0) == 0) {
    print_origin(filename, line_number, f, file_count);

    printf("%.*s\n", (int)(pmatch.rm_eo - pmatch.rm_so),
           current_pos + pmatch.rm_so);

    current_pos += pmatch.rm_eo;
    if (pmatch.rm_so == pmatch.rm_eo) {
      current_pos++;
    }
  }
}

void print_origin(const char *filename, int line_number, flags f,
                  int file_count) {
  if (!f.h && file_count > 1) {
    printf("%s:", filename);
  }
  if (f.n) {
    printf("%d:", line_number);
  }
}

void print_results(const char *filename, int match_count, int file_has_match,
                   flags f, int file_count) {
  if (f.l && file_has_match) {
    printf("%s\n", filename);
  } else if (f.c && !f.l) {
    if (!f.h && file_count > 1) {
      printf("%s:", filename);
    }
    printf("%d\n", match_count);
  }
}