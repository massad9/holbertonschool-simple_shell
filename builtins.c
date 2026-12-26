#include "shell.h"

/**
 * handle_builtin - Runs a built-in command if args[0] is one
 * @args: The words of the command
 * @line: The input line, freed before exiting
 * @status: The status of the last command
 *
 * Return: 1 if a built-in ran, 0 otherwise
 */
int handle_builtin(char **args, char *line, int status)
{
	int i;

	if (strcmp(args[0], "exit") == 0)
	{
		free(line);
		exit(status);
	}
	if (strcmp(args[0], "env") == 0)
	{
		for (i = 0; environ[i] != NULL; i++)
			printf("%s\n", environ[i]);
		fflush(stdout);
		return (1);
	}
	return (0);
}
