#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>

static int wait_key(void) {
    int c = getc(stdin);
    if (c == EOF && ferror(stdin)) {
        fprintf(stderr, "Error waiting for key: %s\n", strerror(errno));
        return 0;
    }
    return 1;
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <file> <N>\n", argv[0]);
        fprintf(stderr, "N = 0 -> continuous output\n");
        return 1;
    }

    const char *filename = argv[1];
    char *endptr = NULL;
    long N = strtol(argv[2], &endptr, 10);
    if (*endptr != '\0' || N < 0) {
        fprintf(stderr, "Invalid N: %s\n", argv[2]);
        return 1;
    }

    FILE *in = fopen(filename, "r");
    if (!in) {
        fprintf(stderr, "Error opening '%s': %s\n",
                filename, strerror(errno));
        return 1;
    }

    int c;
    long line_count = 0;

    while (1) {
        c = fgetc(in);
        if (c == EOF) {
            if (ferror(in)) {
                fprintf(stderr, "Error reading '%s': %s\n",
                        filename, strerror(errno));
                fclose(in);
                return 1;
            }
            break;
        }

        if (putc(c, stdout) == EOF) {
            fprintf(stderr, "Error writing to stdout: %s\n",
                    strerror(errno));
            fclose(in);
            return 1;
        }

        if (c == '\n' && N > 0) {
            line_count++;
            if (line_count >= N) {
                fprintf(stdout, "\n--- Press any key to continue ---\n");
                fflush(stdout);
                if (!wait_key()) {
                    fclose(in);
                    return 1;
                }
                line_count = 0;
            }
        }
    }

    if (fclose(in) == EOF) {
        fprintf(stderr, "Error closing '%s': %s\n",
                filename, strerror(errno));
        return 1;
    }

    return 0;
}