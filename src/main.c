#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[])
{
  setbuf(stdout, NULL);

  // print a prompt
  while (1)
  {
    printf("$ ");

    // handle invalid commands
    char command[20];
    fgets(command, sizeof(command), stdin);
    command[strcspn(command, "\n")] = '\0';
    printf("%s: command not found\n", command);
    free(command);

    return 0;
  }
