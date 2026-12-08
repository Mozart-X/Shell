
#include <stdio.h>
#include <string.h>
#include <stdlib.h>        // getenv()
#include <unistd.h>
#include <sys/types.h>   // pid_t type
#include <sys/wait.h>    // waitpid()

int main(void)
{
    char shell_input[1024] = {0};
    char shell_buffer[1024] = {0};

    printf("Welcome to Mozart's Shell\n");

    while (1)
    {
        printf(">> ");
        fflush(stdout);

        if (fgets(shell_input, sizeof(shell_input), stdin) == NULL)
            break;

        shell_input[strcspn(shell_input, "\n")] = '\0';

        if (shell_input[0] == '\0')
            continue;

        // Parse command and arguments
        char *args[64];
        int argc = 0;

        char *token = strtok(shell_input, " \t");

        while (token != NULL && argc < 63)
        {
            args[argc++] = token;
            token = strtok(NULL, " \t");
        }

        args[argc] = NULL;

        if (strcmp(args[0], "exit") == 0)
        {
            break;
        }
        else if (strcmp(args[0], "help") == 0)
        {
            printf("Available commands:\n");
            printf("  -> hello\n");
            printf("  -> pwd\n");
            printf("  -> cd <directory>\n");
            printf("  -> clear\n");
            printf("  -> exit\n");
            printf("  -> External programs: ls, cat, gcc, etc.\n");
        }
        else if (strcmp(args[0], "hello") == 0)
        {
            printf("Hello Mozart...\n");
        }
        else if (strcmp(args[0], "pwd") == 0)
        {
            if (getcwd(shell_buffer, sizeof(shell_buffer)) == NULL)
                perror("pwd");
            else
                printf("%s\n", shell_buffer);
        }
        else if (strcmp(args[0], "cd") == 0)
        {
            char *path = args[1];

            if (path == NULL)
                path = getenv("HOME");

            if (path == NULL || chdir(path) != 0)
                perror("cd");
        }
        else if (strcmp(args[0], "clear") == 0)
        {
            printf("\033[H\033[J");
        }
        else
        {
            fflush(NULL);

            pid_t pid = fork();

            if (pid < 0)
            {
                perror("fork");
            }
            else if (pid == 0)
            {
                execvp(args[0], args);

                perror("execvp");
                _exit(127);
            }
            else
            {
                int status;

                if (waitpid(pid, &status, 0) == -1)
                    perror("waitpid");
            }
        }
    }

    printf("Shell stopped...\n");

    return 0;
}
