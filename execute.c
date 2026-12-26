#include "shell.h"

/**
 * execute - Runs an external command in a child process
 * @args: The words of the command
 * @name: Name of the shell (argv[0]), used in error messages
 * @count: Number of the current input line
 *
 * Return: The exit status of the command
 */
int execute(char **args, const char *name, unsigned int count)
{
	char *path;
	int status = 0, wstatus;
	pid_t pid;

	path = find_command(args[0], &status);
	if (path == NULL)
	{
		fprintf(stderr, "%s: %u: %s: %s\n", name, count, args[0],
			status == 126 ? "Permission denied" : "not found");
		return (status);
	}
	pid = fork();
	if (pid == 0)
	{
		execve(path, args, environ);
		perror(name);
		_exit(126);
	}
	free(path);
	if (pid == -1 || waitpid(pid, &wstatus, 0) == -1)
	{
		perror(name);
		return (1);
	}
	if (WIFEXITED(wstatus))
		return (WEXITSTATUS(wstatus));
	return (128 + WTERMSIG(wstatus));
}
