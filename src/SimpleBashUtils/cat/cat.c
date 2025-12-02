#include "cat.h"

int main(int argc, char *argv[]) {
  flags f = parse_flags(argc, argv);
  int error_occurred = 0;

  if (optind == argc) {
    cat(stdin, f);
  } else {
    for (int i = optind; i < argc; i++) {
      FILE *file = NULL;
      file = fopen(argv[i], "r");

      if (file) {
        cat(file, f);
        fclose(file);
      } else {
        fprintf(stderr, "cat: %s: %s\n", argv[i], strerror(errno));
        error_occurred = 1;
      }
    }
  }

  return error_occurred;
}

flags parse_flags(int argc, char *argv[]) {
  flags f = {0, 0, 0, 0, 0, 0, 0, 0};
  int opt;
  int error = 0;

  while (!error && (opt = getopt_long(argc, argv, "bEensTtv", long_options,
                                      NULL)) != -1) {
    switch (opt) {
      case 'b':
        f.b = 1;
        break;
      case 'E':
        f.E = 1;
        break;
      case 'e':
        f.e = 1;
        f.v = 1;
        break;
      case 'n':
        f.n = 1;
        break;
      case 's':
        f.s = 1;
        break;
      case 'T':
        f.T = 1;
        break;
      case 't':
        f.t = 1;
        f.v = 1;
        break;
      case 'v':
        f.v = 1;
        break;
      default:
        fprintf(stderr, "Error, usage: %s and flags\n", argv[0]);
        error = 1;

        f = (flags){0, 0, 0, 0, 0, 0, 0, 0};
        break;
    }
  }

  if (!error && f.b) {
    f.n = 0;
  }

  return f;
}

void print_with_flags(int c, flags f) {
  if ((f.t || f.T) && c == '\t') {
    printf("^I");
  } else if (f.v && !(c == '\n' || c == '\t')) {
    if (c >= 0 && c < 32) {
      printf("^%c", c + 64);
    } else if (c == 127) {
      printf("^?");
    } else if (c >= 0) {
      putchar(c);
    }
  } else if (c >= 0) {
    putchar(c);
  }
}

void cat(FILE *file, flags f) {
  int prev = '\n';
  int curr;
  int line_number = 1;
  int empty_line = 0;
  int should_print = 1;

  while ((curr = fgetc(file)) != EOF) {
    should_print = 1;

    if (prev == '\n') {
      if (f.s && curr == '\n') {
        if (empty_line) {
          should_print = 0;
        }
        empty_line = 1;
      } else {
        empty_line = 0;
      }

      if (should_print) {
        if ((f.b && curr != '\n') || (f.n && !f.b)) {
          printf("%6d\t", line_number++);
        } else if (f.n) {
          printf("%6d\t", line_number++);
        } else if (f.b && curr == '\n' && (f.e || f.E)) {
          printf("      \t");
        }
      }
    }

    if (should_print) {
      if (curr == '\n') {
        if (f.e || f.E) {
          putchar('$');
        }
        putchar('\n');
      } else {
        print_with_flags(curr, f);
      }
    }

    prev = curr;
  }
}
