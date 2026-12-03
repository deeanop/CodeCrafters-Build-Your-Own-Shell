#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
            printf("%s: not found\n", command + 5);
        else
          printf("%s: command not found\n", command);
      }
    }
  }
  return 0;
}
