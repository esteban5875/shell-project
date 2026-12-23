#define _GNU_SOURCE
#include <dirent.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

#include "../include/built_ins.h"

void type_built_in(char** argv, const Built_in built_in_table[], size_t built_in_table_size){
    char* command = argv[1];

    for (size_t i = 0; i < built_in_table_size; i++)
    {
        if (strcmp(command, built_in_table[i].string_name) == 0)
        {
            printf("%s is a shell builtin\n", command);
            return;
        }
    }

    const char* path = getenv("PATH");

    if (path == NULL){
        fprintf(stderr, "PATH is not set\n");
        return;
    }

    char* path_copy = strdup(path);

    if (path_copy == NULL){
        fprintf(stderr, "Error copying PATH\n");
        return;
    }

    char *p = path_copy, *dir;

    while ((dir = strsep(&p, ":")) != NULL)
    {
        if (*dir == '\0') dir = ".";          

        DIR *d = opendir(dir);
        
        if (!d) continue;

        struct dirent *e;
        
        while ((e = readdir(d)) != NULL)
        {
            if (strcmp(e->d_name, ".") == 0 || strcmp(e->d_name, "..") == 0) continue;
            
            char full[PATH_MAX];
            snprintf(full, sizeof full, "%s/%s", dir, e->d_name);
            
            if (strcmp(e->d_name, command) == 0 && access(full, X_OK) == 0){
                printf("%s is %s\n", command, full);
                return;
            }
        }

        closedir(d);
    }
    
    free(path_copy);
    printf("%s: not found\n", command);
};