# Custom C Shell

A lightweight command-line shell written in C.

## How It Works
- Reads user input and splits it into arguments
- Handles built-in commands (like `cd` and `exit`) directly in the shell process
- Uses `fork()`, `execvp()`, and `waitpid()` to run external programs

## Build & Run
```bash
gcc -Wall -Wextra -o myshell main.c
./myshell