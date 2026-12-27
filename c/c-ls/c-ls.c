#include <dirent.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <time.h>

int main(int argc, char *argv[])
{
    bool is_simple_display = 0;

    // parse arguments
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-s") == 0) {
            is_simple_display = 1;
        }
    }

    // opendir is POSIX, provided by MinGW-w64
    DIR *dir;
    dir = opendir(".");
    if (dir == NULL) {
        perror("Could not open dir.");
        return EXIT_FAILURE;
    }

    struct dirent *entry;
    while ((entry = readdir(dir)) != NULL) {

        if (is_simple_display == 1) {
            puts(entry->d_name);
        } else {
            struct stat info;
            if (stat(entry->d_name, &info) != 0) {
                perror(entry->d_name);
                continue;
            }

            printf("%-20s            LastModified: %s", entry->d_name,
                   ctime(&info.st_mtime));
        }
    }

    (void)closedir(dir);
    return EXIT_SUCCESS;
}
