#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <dirent.h>

static void list_dir(const char *path) {
    DIR *dir = opendir(path);
    if (!dir) {
        fprintf(stderr, "Error opening directory '%s': %s\n",
                path, strerror(errno));
        return;
    }

    printf("Directory: %s\n", path);

    struct dirent *entry;
    while ((entry = readdir(dir)) != NULL) {
        printf("  %s\n", entry->d_name);
    }

    if (closedir(dir) == -1) {
        fprintf(stderr, "Error closing directory '%s': %s\n",
                path, strerror(errno));
    }
}

int main(int argc, char *argv[]) {
    list_dir(".");

    if (argc >= 2) {
        list_dir(argv[1]);
    }

    return 0;
}