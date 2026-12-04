#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int isCommand(char *word)
{
  int ok = 0;
  char commands[][20] = {"exit", "echo", "type"};
  for (int i = 0; i < 20; i++)
  {
    if (strcmp(word, commands[i]) == 0)
    {
      ok = 1;
      break;
    }
  }
  return ok;
}

void find_executable(char *command)
{
  char *env_path = getenv("PATH");
  char *save_env_path = strdup(env_path);
  char *dir = strtok(env_path, ":");
  while (dir != NULL)
  {
    char full_path[1024];
    snprintf(full_path, sizeof(full_path), "%s/%s", dir, command);
    if (access(full_path, X_OK))
      printf("%s is %s\n", command, full_path);
    dir = strtok(NULL, ":");
  }
}

int main(int argc, char *argv[])
{
  setbuf(stdout, NULL);

  // implement a REPL
  while (1)
  {
    // print a prompt
    printf("$ ");

    // handle invalid commands
    char command[50];
    fgets(command, sizeof(command), stdin);
    command[strcspn(command, "\n")] = '\0';

    // implement exit
    if (strcmp(command, "exit") == 0)
      break;
    else
    {
      // implement echo
      if (strncmp(command, "echo ", 5) == 0)
        printf("%s\n", command + 5);
      else
      {
        // implement type
        if (strncmp(command, "type ", 5) == 0)
          if (isCommand(command + 5))
            printf("%s is a shell builtin\n", command + 5);
          else
            find_executable(command + 5);
        else
          printf("%s: command not found\n", command);
      }
    }
  }
  return 0;
}
