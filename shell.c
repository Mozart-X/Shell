#include <stdio.h>
#include <string.h>
#include <direct.h>
#include <stdlib.h>

int main()
{
    char shell_input[1024] = {0};
    char shell_buffer[1024] = {0};
    printf("Welcome to Mozart's Shell\n");

    while (1)
    {

        printf(">>");
        if (fgets(shell_input, sizeof(shell_input), stdin) == NULL) // Null | EOF check and getting input into buffer
            break;

        shell_input[strcspn(shell_input, "\n")] = '\0'; // Removing removing "\n" from fgets input_buffer

        if (shell_input[0] == '\0')
            continue;
        if (strcmp(shell_input, "exit") == 0) // Checking keywords
            break;

        else if (strcmp(shell_input, "help") == 0) //To display help
        {
            printf("Available commands:\n");
            printf("  ->hello\n");
            printf("  ->pwd\n");
            printf("  ->cd <directory>\n");
            printf("  ->clear\n");
            printf("  ->exit\n");
        }

        else if (strcmp(shell_input, "hello") == 0)
            printf("Hello Mozart...\n");

        else if (strcmp(shell_input, "pwd") == 0)
        {
            if (_getcwd(shell_buffer, sizeof(shell_buffer)) == NULL)
                break;
            else
                printf("%s\n", shell_buffer);
        }
        else if (strcmp(shell_input, "cd") == 0)

        {
            printf("No directory specified\n");
        }
        else if (strncmp(shell_input, "cd ", 3) == 0)
        {
            char *path = shell_input + 3;

            if (_chdir(path) != 0)
                perror("cd");
        }
        else if (strcmp(shell_input, "clear") == 0)  //To clear terminal
            system("cls");

        else
            printf("Unknown command...\n");
    }

    printf("Shell stopped....\n");
    return 0;
}