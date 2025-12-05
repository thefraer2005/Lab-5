#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <source> <dest>\n", argv[0]);
        return 1;
    }

    const char *src_name = argv[1];
    const char *dst_name = argv[2];

    struct stat st;
    if (stat(src_name, &st) == -1) {
        fprintf(stderr, "Error stat '%s': %s\n",
                src_name, strerror(errno));
        return 1;
    }

    FILE *src = fopen(src_name, "r");
    if (!src) {
        fprintf(stderr, "Error opening '%s': %s\n",
                src_name, strerror(errno));
        return 1;
    }

    FILE *dst = fopen(dst_name, "w");
    if (!dst) {
        fprintf(stderr, "Error opening '%s': %s\n",
                dst_name, strerror(errno));
        fclose(src);
        return 1;
    }

    int c;
    while (1) {
        c = fgetc(src);
        if (c == EOF) {
            if (ferror(src)) {
                fprintf(stderr, "Error reading '%s': %s\n",
                        src_name, strerror(errno));
                fclose(src);
                fclose(dst);
                return 1;
            }
            break;
        }

        if (fputc(c, dst) == EOF) {
            fprintf(stderr, "Error writing '%s': %s\n",
                    dst_name, strerror(errno));
            fclose(src);
            fclose(dst);
            return 1;
        }
    }

    if (fchmod(fileno(dst), st.st_mode) == -1) {
        fprintf(stderr, "Error fchmod '%s': %s\n",
                dst_name, strerror(errno));
    }

    if (fclose(src) == EOF) {
        fprintf(stderr, "Error closing '%s': %s\n",
                src_name, strerror(errno));
        fclose(dst);
        return 1;
    }

    if (fclose(dst) == EOF) {
        fprintf(stderr, "Error closing '%s': %s\n",
                dst_name, strerror(errno));
        return 1;
    }

    return 0;
}