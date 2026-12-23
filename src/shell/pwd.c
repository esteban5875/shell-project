#include <stdio.h>
#include <unistd.h>

void pwd_built_in() {
    char buffer[1024];

    if(getcwd(buffer, sizeof buffer) == NULL){
        perror("pwd");
        return;
    } 

    printf("%s\n", buffer);
}
