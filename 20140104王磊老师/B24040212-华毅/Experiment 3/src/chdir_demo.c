#define _POSIX_C_SOURCE 200809L
#include <limits.h>
#include <stdio.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
    if (argc != 2) {
        fprintf(stderr, "Usage: %s DIRECTORY\n", argv[0]);
        return 1;
    }

    char path[PATH_MAX];
    if (getcwd(path, sizeof path) == NULL) {
        perror("getcwd");
        return 1;
    }
    printf("Before: %s\n", path);
    if (chdir(argv[1]) == -1) {
        perror(argv[1]);
        return 1;
    }
    if (getcwd(path, sizeof path) == NULL) {
        perror("getcwd");
        return 1;
    }
    printf("After:  %s\n", path);
    return 0;
}
