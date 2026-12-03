#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>

int main(void)
{
    char command[2000];
    char *arguments[10];
    char *token;

    while (1) {
        printf("shell> ");

        if (fgets(command, sizeof(command), stdin) == NULL) {
            break;
        }

        size_t len = strlen(command);    

        if (len > 0 && command[len - 1] == '\n') {
            command[len - 1] = '\0';
        }

        token = strtok(command, " ");

        if (token == NULL) {
            continue;
        }

        arguments[0] = token;

        if (token[0] == 'e' &&
            token[1] == 'x' &&
            token[2] == 'i' &&
            token[3] == 't' &&
            token[4] == '\0') {
            break;
        }   

        int i;

        for (i = 1; i < 9; i++) {
            token = strtok(NULL, " ");

            if (token == NULL) {
                break;
            }

            arguments[i] = token;
        }

        arguments[i] = NULL;

        int pid = fork();

        if (pid > 0) {
            wait(NULL);
        }

        else if (pid == 0) {
            execvp(arguments[0], arguments);
            printf("execvp failed\n");
            exit(-1);
        }

        else {
            printf("fork failed\n");
            continue;
        }
    }
    return 0;
}