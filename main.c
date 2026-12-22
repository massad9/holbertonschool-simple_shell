#include "shell.h"

int main(void)
{
	char *line = NULL;
	size_t cap = 0;
	ssize_t nread;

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
		printf("%s", line);
	}
}