#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[])
{
  setbuf(stdout, NULL);

  // print a prompt
  printf("$ ");

  // handle invalid commands
  char *command = NULL;
  command = (char *)malloc(20 * sizeof(char));
  fgets(command, sizeof(command), stdout);
  command[strcspn(command, "\n")] = '\0';
  printf("%s: command not found\n", command);
  free(command);

  return 0;
}
