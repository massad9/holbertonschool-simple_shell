#include "shell.h"

/**
 * main - Entry point for the simple shell
 * @argc: Number of arguments
 * @argv: Array of argument strings
 *
 * Return: Always 0
 */
int main(int argc, char **argv)
{
	char *line = NULL, *args[64];
	size_t cap = 0, i;
	ssize_t nread;
	pid_t pid;

	(void)argc;
	while (1)
	{
		if (isatty(STDIN_FILENO))
			printf("#cisfun$ "), fflush(stdout);
		nread = getline(&line, &cap, stdin);
		if (nread == -1)
			return (free(line), 0);
		i = 0;
		args[i] = strtok(line, " \t\n\r");
		while (args[i] && i < 63)
			args[++i] = strtok(NULL, " \t\n\r");
		args[i] = NULL;
		if (args[0] == NULL)
			continue;
		pid = fork();
		if (pid == -1)
			perror(argv[0]);
		else if (pid == 0)
			execve(args[0], args, environ), perror(argv[0]), _exit(127);
		else
			wait(NULL);
	}
}
