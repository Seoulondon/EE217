#include <stdio.h>

int main(void)
{
    char command[2000];

    while (1) {
        printf("shell> ");
        fflush(stdout);

        if (fgets(command, sizeof(command), stdin) == NULL) {
            break;
        }

        printf("Input: %s", command);
    }

    return 0;
}