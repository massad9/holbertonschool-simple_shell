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
	char *line = NULL, *args[2];
	size_t cap = 0;
	ssize_t nread;
	pid_t pid;

	(void)argc;
	while (1)
	{
		if (isatty(STDIN_FILENO))
			printf("($) "), fflush(stdout);
		nread = getline(&line, &cap, stdin);
		if (nread == -1)
		{
			free(line);
			return (0);
		}
		if (line[nread - 1] == '\n')
			line[nread - 1] = '\0';
		args[0] = line;
		args[1] = NULL;
		pid = fork();
		if (pid == -1)
			perror(argv[0]);
		else if (pid == 0)
		{
			execve(args[0], args, environ);
			perror(argv[0]);
			_exit(127);
		}
		else
			wait(NULL);
	}
}
