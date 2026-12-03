#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

    // exit possibility
    if (strcmp(command, "exit") != 0)
      printf("%s: command not found\n", command);
    else
      break;
  }
  return 0;
}
