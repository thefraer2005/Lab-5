#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>

#define CTRL_F 6

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <output_file>\n", argv[0]);
        return 1;
    }

    const char *filename = argv[1];
    FILE *out = fopen(filename, "w");
    if (!out) {
        fprintf(stderr, "Error opening file '%s': %s\n",
                filename, strerror(errno));
        return 1;
    }

    int c;
    while (1) {
        c = getc(stdin);

        if (c == EOF) {
            if (ferror(stdin)) {
                fprintf(stderr, "Error reading from stdin: %s\n",
                        strerror(errno));
                fclose(out);
                return 1;
            }
            break;
        }

        if (c == CTRL_F) {
            break;
        }

        if (fputc(c, out) == EOF) {
            fprintf(stderr, "Error writing to '%s': %s\n",
                    filename, strerror(errno));
            fclose(out);
            return 1;
        }
    }

    if (fclose(out) == EOF) {
        fprintf(stderr, "Error closing file '%s': %s\n",
                filename, strerror(errno));
        return 1;
    }

    return 0;
}