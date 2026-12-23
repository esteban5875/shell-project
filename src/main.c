#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>
#include <readline/readline.h>
#include <readline/history.h>

#include "./include/built_ins.h"

#define SIZE_OF_BUILTINS_TABLE sizeof(built_ins_table) / sizeof(built_ins_table[0])
#define ARGS_INITIAL_CAPACITY  64

extern void echo_built_in(char **argv);
extern void type_built_in(char **argv, const Built_in built_in_table[], size_t built_in_table_size);
extern void pwd_built_in();
extern void cd_built_in(char** argv, const char* home);

static const Built_in built_ins_table[] = {
  {"exit", EXIT_BUILT_IN},
  {"echo", ECHO_BUILT_IN},
  {"type", TYPE_BUILT_IN},
  {"pwd",  PWD_BUILT_IN},
  {"cd",   CD_BUILT_IN}
};

static Built_in_names built_in_table(const char* name){
  for (size_t i = 0; i < SIZE_OF_BUILTINS_TABLE; i++)
  {
    if(strcmp(built_ins_table[i].string_name, name) == 0){
      return built_ins_table[i].name;
    }
  }
  
  return UNKNOWN_BUILT_IN;
}

static char **parse_args(char *line)
{
    char **args = NULL;
    size_t n = 0;
    char *token = strtok(line, " \t\n");

    for (;;) {
      char **tmp = realloc(args, (n + 1) * sizeof *args);
      
      if (tmp == NULL) {
        perror("realloc");
        free(args);
        return NULL;
      }

      args = tmp;
      args[n++] = token;     
      
      if (token == NULL){
        break;
      }

      token = strtok(NULL, " \t\n");
    }

    return args;
}

int main() {
  // Flush after every printf
  setbuf(stdout, NULL);

  const char *HOME = getenv("HOME");

  if (HOME == NULL || HOME[0] == '\0') {
    fprintf(stderr, "Home directory is not available\n");
    return 1;
  }
    
  for(;;)
  { 
    char *line = readline("$ ");

    if (line == NULL) {
      break;
    }

    if (line[0] != '\0') {
      add_history(line);
    }

    char **argv = parse_args(line);

    if (argv == NULL) {
      free(line);
      continue;
    }

    if (argv[0] == NULL) {
      free(argv);
      free(line);
      continue;
    }

    if (built_in_table(argv[0]) == UNKNOWN_BUILT_IN){
      fflush(NULL);
      pid_t pid = fork();

      if (pid == 0)
      {
        execvp(argv[0], argv);
        
        if (errno == ENOENT){
          printf("%s: command not found\n", argv[0]);
          _exit(126);
        }

        perror(argv[0]);
        _exit(127);
      }

      if (pid > 0)
      {
        waitpid(pid, NULL, 0);
      }
        
      else{
        perror("fork");
      }
    } else {
      switch(built_in_table(argv[0])){
        case EXIT_BUILT_IN:
          free(argv);
          free(line);
          return 0;
        case ECHO_BUILT_IN:
          echo_built_in(argv);
          break;
        case TYPE_BUILT_IN:
          type_built_in(argv, built_ins_table, SIZE_OF_BUILTINS_TABLE);
          break;
        case PWD_BUILT_IN:
          pwd_built_in();
          break;
        case CD_BUILT_IN:
          cd_built_in(argv, HOME);
          break;
        default:
          break;
      }
    }

    free(argv);
    free(line);
    setbuf(stdout, NULL);
  }

  return 0;
}
