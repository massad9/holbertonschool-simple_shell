# Simple Shell

Hi ^_^ This is our simple shell project for Holberton School. It's a basic UNIX command-line interpreter (`hsh`) written in C.

## What it does
It reads a line from the user, splits it into words, and runs it:

1. If the command is a built-in, the shell runs it itself.
2. Otherwise it looks for the program, using `PATH` when the name has no `/`.
3. If the program exists, it creates a child process with `fork`, runs it with `execve`, and waits for it to finish.
4. If it does not exist, it prints an error and does not call `fork`.

## Built-ins
- `exit`: leave the shell with the status of the last command
- `env`: print the current environment

## How to compile
```bash
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 *.c -o hsh
```

## How to run it
- Interactive mode:
```bash
./hsh
#cisfun$ ls
```

- Non-interactive mode:
```bash
echo "/bin/ls" | ./hsh
```

## Files
- `main.c`: main loop and splitting the input line
- `execute.c`: running commands with `fork` and `execve`
- `path.c`: reading `PATH` and finding programs
- `builtins.c`: `exit` and `env`
- `shell.h`: header file and includes
- `man_1_simple_shell`: man page for the shell
- `AUTHORS`: people who worked on this project
