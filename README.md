# Simple Shell

Hi ^_^ This is our simple shell project for Holberton School. It's a basic UNIX command-line interpreter (`hsh`) written in C.

## What it does
It reads commands from the user, creates a child process with `fork`, runs the command with `execve`, and waits for it to finish.

## How to compile
```bash
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 *.c -o hsh
```

## How to run it
-Interactive mode:
```bash
./hsh
($) /bin/ls
```

-Non-interactive mode:
```bash
echo "/bin/ls" | ./hsh
```

## Files
- `main.c`: main loop and running commands
- `shell.h`: header file and includes
- `man_1_simple_shell`: man page for the shell
- `AUTHORS`: people who worked on this project
