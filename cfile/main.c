#include <stdio.h>
#include <string.h>

void show_help(void)
{
    printf("\n");
    printf("================================\n");
    printf("          CFILE UTILITY\n");
    printf("================================\n");
    printf("Usage: cfile <command> <file>\n\n");

    printf("Commands:\n");
    printf("  create <file>          Create an empty file\n");
    printf("  read <file>            Read file contents\n");
    printf("  append <file> \"text\"   Append text to a file\n");
    printf("  delete <file>          Delete a file\n");
    printf("  info <file>            Show file information\n");
    printf("  help                   Display this help\n");

    printf("================================\n\n");
}

int main(int argc, char *argv[])
{

    if (argc == 2 && strcmp(argv[1], "help") == 0)
    {
        show_help();
        return 0;
    }

    if (argc < 2)
    {
        printf("No command provided. Use '....exe help'.\n");
        return 1;
    }

    if (argc > 4)
    {
        printf("Too many arguments\nUse '....exe help' for arguments");
        return 1;
    }

    if ((strcmp(argv[1], "create") == 0))
    {
        if (argc != 3)
        {
            printf("Usage: cfile create <file>\n");
            return 1;
        }
        FILE *file = fopen(argv[2], "w");

        if (file == NULL)
        {
            perror("File creation failed");
            return 1;
        }
        printf("Created: %s\n", argv[2]);
        fclose(file);
    }
    else if ((strcmp(argv[1], "append") == 0))
    {
        if (argc != 4)
        {
            printf("Usage: cfile append <file> \"text\"\n");
            return 1;
        }
        FILE *file = fopen(argv[2], "a");
        if (file == NULL)
        {
            perror("append");
            return 1;
        }
        fprintf(file, "%s\n", argv[3]);
        fclose(file);
        printf("Appended: %s\n", argv[2]);
    }
    else if ((strcmp(argv[1], "read") == 0))
    {
        if (argc != 3)
        {
            printf("Usage: cfile read <file>\n");
            return 1;
        }
        char buffer[1024];
        FILE *file = fopen(argv[2], "r");

        if (file == NULL)
        {
            perror("read");
            return 1;
        }
        while ((fgets(buffer, sizeof(buffer), file)) != NULL)
        {
            printf("%s", buffer);
        }
        fclose(file);
    }
    else
    {
        printf("Unknown Command");
        return 1;
    }
    return 0;
}