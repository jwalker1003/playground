#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <time.h>

int main(void)
{
    // opendir is POSIX, provided by MinGW-w64
    DIR *dir;
    dir = opendir(".");
    if (dir == NULL) {
        perror("Could not open dir.");
        return EXIT_FAILURE;
    }

    struct dirent *entry;
    while ((entry = readdir(dir)) != NULL) {
        struct stat info;
        if (stat(entry->d_name, &info) != 0) {
            perror(entry->d_name);
            continue;
        }

        printf("%-20s            LastModified: %s", entry->d_name,
               ctime(&info.st_mtime));
    }

    (void)closedir(dir);
    return EXIT_SUCCESS;
}
