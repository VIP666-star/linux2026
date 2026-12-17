#include <dirent.h>
#include <errno.h>
#include <stdio.h>

int main(void)
{
    DIR *dir = opendir(".");
    if (dir == NULL) {
        perror("opendir");
        return 1;
    }

    int status = 0;
    for (;;) {
        errno = 0;
        struct dirent *entry = readdir(dir);
        if (entry == NULL) {
            if (errno != 0) {
                perror("readdir");
                status = 1;
            }
            break;
        }
        if (puts(entry->d_name) == EOF) {
            perror("puts");
            status = 1;
            break;
        }
    }
    if (closedir(dir) == -1 || fflush(stdout) == EOF) {
        perror("closedir/fflush");
        status = 1;
    }
    return status;
}
