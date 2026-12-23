#include <unistd.h> 
#include <stdio.h>
#include <errno.h>
#include <string.h>

void cd_built_in(char** argv, const char* home){
    if (argv[1] != NULL && argv[2] != NULL) {
        fprintf(stderr, "cd: too many arguments\n");
        return;
    }

    const char *dir;

    if (!argv[1] || strcmp(argv[1], "~") == 0){
        dir = home;
    } else {
        dir = argv[1];
    }

    if (dir == NULL) {
        fprintf(stderr, "cd: HOME not set\n");
        return;
    }

    if (chdir(dir) != 0) {
        fprintf(stderr, "cd: %s: %s\n", dir, strerror(errno));
    }
};
