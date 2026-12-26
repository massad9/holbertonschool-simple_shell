#include "shell.h"

/**
 * _getenv - Gets the value of an environment variable
 * @name: Name of the variable
 *
 * Return: Pointer to the value, or NULL if it does not exist
 */
char *_getenv(const char *name)
{
	size_t len = strlen(name);
	int i;

	for (i = 0; environ[i] != NULL; i++)
	{
		if (strncmp(environ[i], name, len) == 0 && environ[i][len] == '=')
			return (environ[i] + len + 1);
	}
	return (NULL);
}

/**
 * check_file - Checks if a file can be executed
 * @file: Path of the file
 *
 * Return: 0 if executable, 126 if not allowed, 127 if not found
 */
static int check_file(const char *file)
{
	struct stat st;

	if (stat(file, &st) == -1)
		return (127);
	if (!S_ISREG(st.st_mode) || access(file, X_OK) == -1)
		return (126);
	return (0);
}

/**
 * join_path - Builds "directory/command"
 * @dir: Start of the directory inside PATH
 * @len: Length of the directory, 0 means the current directory
 * @cmd: The command name
 *
 * Return: A new string that must be freed, or NULL if malloc fails
 */
static char *join_path(const char *dir, size_t len, const char *cmd)
{
	char *full = malloc(len + strlen(cmd) + 2);

	if (full == NULL)
		return (NULL);
	if (len == 0)
	{
		strcpy(full, cmd);
		return (full);
	}
	memcpy(full, dir, len);
	full[len] = '/';
	strcpy(full + len + 1, cmd);
	return (full);
}

/**
 * find_command - Finds the file to run for a command
 * @cmd: The command typed by the user
 * @status: Set to 0, 126 or 127 depending on the result
 *
 * Return: A path that must be freed, or NULL if it cannot be run
 */
char *find_command(const char *cmd, int *status)
{
	const char *dir = _getenv("PATH");
	char *full;
	size_t len;
	int result;

	if (strchr(cmd, '/') != NULL)
	{
		*status = check_file(cmd);
		return (*status == 0 ? strdup(cmd) : NULL);
	}
	if (dir == NULL)
		dir = DEFAULT_PATH;
	*status = 127;
	while (1)
	{
		len = strcspn(dir, ":");
		full = join_path(dir, len, cmd);
		if (full == NULL)
			break;
		result = check_file(full);
		if (result == 0)
		{
			*status = 0;
			return (full);
		}
		free(full);
		if (result == 126)
			*status = 126;
		if (dir[len] == '\0')
			break;
		dir += len + 1;
	}
	return (NULL);
}
