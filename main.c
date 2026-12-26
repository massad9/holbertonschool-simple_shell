#include "shell.h"

/**
 * split_line - Splits a line into an array of words
 * @line: The line to split (it is modified)
 * @args: Array that receives the words, ends with NULL
 */
void split_line(char *line, char **args)
{
	int i = 0;

	args[0] = strtok(line, DELIMITERS);
	while (args[i] != NULL && i < MAX_ARGS - 1)
	{
		i++;
		args[i] = strtok(NULL, DELIMITERS);
	}
	args[i] = NULL;
}

/**
 * main - Entry point for the simple shell
 * @argc: Number of arguments
 * @argv: Array of argument strings
 *
 * Return: The status of the last command
 */
int main(int argc, char **argv)
{
	char *line = NULL, *args[MAX_ARGS];
	size_t cap = 0;
	unsigned int count = 0;
	int status = 0, interactive = isatty(STDIN_FILENO);

	(void)argc;
	while (1)
	{
		if (interactive)
		{
			printf("#cisfun$ ");
			fflush(stdout);
		}
		if (getline(&line, &cap, stdin) == -1)
			break;
		count++;
		split_line(line, args);
		if (args[0] == NULL || handle_builtin(args, line, status))
			continue;
		status = execute(args, argv[0], count);
	}
	if (interactive)
		printf("\n");
	free(line);
	return (status);
}
