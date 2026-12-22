#include "shell.h"

int main(void)
{
	char *line = NULL;
	size_t cap = 0;
	ssize_t nread;
	char *args[2];
	pid_t pid;

	while (1)
	{
		if (isatty(STDIN_FILENO))
			printf("($) ");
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
		if (pid == 0)
		{
			execve(args[0], args, environ);
			perror("./hsh");
			_exit(127);
		}
		else
		{
			wait(NULL);
		}
	}
}