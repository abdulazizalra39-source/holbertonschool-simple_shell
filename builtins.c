#include "main.h"

/**
 * print_env - prints the current environment
 */
void print_env(void)
{
	int i;

	if (environ == NULL)
		return;
	for (i = 0; environ[i] != NULL; i++)
	{
		write(STDOUT_FILENO, environ[i], strlen(environ[i]));
		write(STDOUT_FILENO, "\n", 1);
	}
}

/**
 * handle_builtin - runs the exit and env built-ins
 * @args: the command and its arguments
 * @line: the line buffer, freed before exiting
 * @status: exit status of the previous command
 *
 * Return: 1 if a built-in was run, 0 otherwise
 */
int handle_builtin(char **args, char *line, int status)
{
	if (strcmp(args[0], "exit") == 0)
	{
		free(args);
		free(line);
		exit(status);
	}
	if (strcmp(args[0], "env") == 0)
	{
		print_env();
		return (1);
	}
	return (0);
}
