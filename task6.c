#define _XOPEN_SOURCE 700

#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>
#include <limits.h>

static FILE *g_out = NULL;
static long long g_total_files = 0;
static long long g_min_size = 0;
static long long g_max_size = 0;

static void traverse(const char *dirpath) {
    DIR *dir = opendir(dirpath);
    if (!dir) {
        fprintf(stderr, "Cannot open directory '%s': %s\n",
                dirpath, strerror(errno));
        return;
    }

    struct dirent *entry;
    char path[PATH_MAX];

    while ((entry = readdir(dir)) != NULL) {
        if (strcmp(entry->d_name, ".") == 0 ||
            strcmp(entry->d_name, "..") == 0) {
            continue;
        }

        int n = snprintf(path, sizeof(path), "%s/%s",
                         dirpath, entry->d_name);
        if (n < 0 || n >= (int)sizeof(path)) {
            fprintf(stderr, "Path too long: %s/%s\n",
                    dirpath, entry->d_name);
            continue;
        }

        struct stat st;
        if (lstat(path, &st) == -1) {
            fprintf(stderr, "lstat failed for '%s': %s\n",
                    path, strerror(errno));
            continue;
        }

        if (S_ISDIR(st.st_mode)) {
            traverse(path);
        } else if (S_ISREG(st.st_mode)) {
            g_total_files++;
            long long size = (long long)st.st_size;

            if (size >= g_min_size && size <= g_max_size) {
                fprintf(g_out, "%s\t%s\t%lld\n",
                        path, entry->d_name, size);
            }
        }
    }

    if (closedir(dir) == -1) {
        fprintf(stderr, "Error closing directory '%s': %s\n",
                dirpath, strerror(errno));
    }
}

int main(int argc, char *argv[]) {
    if (argc < 5) {
        fprintf(stderr,
                "Usage: %s <start_dir> <min_size> <max_size> <output_file>\n",
                argv[0]);
        return 1;
    }

    const char *start_dir = argv[1];
    char *endptr = NULL;

    g_min_size = strtoll(argv[2], &endptr, 10);
    if (*endptr != '\0' || g_min_size < 0) {
        fprintf(stderr, "Invalid min_size: %s\n", argv[2]);
        return 1;
    }

    g_max_size = strtoll(argv[3], &endptr, 10);
    if (*endptr != '\0' || g_max_size < g_min_size) {
        fprintf(stderr, "Invalid max_size: %s\n", argv[3]);
        return 1;
    }

    const char *out_name = argv[4];
    g_out = fopen(out_name, "w");
    if (!g_out) {
        fprintf(stderr, "Error opening '%s': %s\n",
                out_name, strerror(errno));
        return 1;
    }

    traverse(start_dir);

    if (fclose(g_out) == EOF) {
        fprintf(stderr, "Error closing '%s': %s\n",
                out_name, strerror(errno));
        return 1;
    }

    printf("Total regular files checked: %lld\n", g_total_files);
    return 0;
}