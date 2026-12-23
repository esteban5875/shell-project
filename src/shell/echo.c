#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void echo_built_in(char **argv)
{
    for (size_t i = 1; argv[i] != NULL; i++)
        printf("%s%s", i > 1 ? " " : "", argv[i]);
    putchar('\n');
}