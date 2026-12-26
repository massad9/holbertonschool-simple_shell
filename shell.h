#ifndef SHELL_H
#define SHELL_H

#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>

#define MAX_ARGS 1024
#define DELIMITERS " \t\n\r"
#define DEFAULT_PATH "/usr/local/sbin:/usr/local/bin:/usr/sbin:/usr/bin:/sbin:/bin"

extern char **environ;

void split_line(char *line, char **args);
char *_getenv(const char *name);
char *find_command(const char *cmd, int *status);
int execute(char **args, const char *name, unsigned int count);
int handle_builtin(char **args, char *line, int status);

#endif /* SHELL_H */
