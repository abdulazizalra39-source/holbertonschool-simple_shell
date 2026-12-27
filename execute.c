#include "main.h"

/**
 * print_error - prints an error message in the same format as sh
 * @prog: name of the shell (argv[0])
 * @count: line number of the command
 * @cmd: the command that failed
 * @msg: the error message
 */
void print_error(char *prog, unsigned long count, char *cmd, char *msg)
{
	fprintf(stderr, "%s: %lu: %s: %s\n", prog, count, cmd, msg);
}

/**
 * run_command - finds and executes an external command
 * @args: the command and its arguments
 * @prog: name of the shell (argv[0])
 * @count: line number of the command
 * @status: exit status of the previous command (unused)
 *
 * Return: exit status of the command
 */
int run_command(char **args, char *prog, unsigned long count, int status)
{
	char *path;
	pid_t pid;
	int wstatus;

	(void)status;
	path = find_path(args[0]);
	if (path == NULL)
	{
		print_error(prog, count, args[0], "not found");
		return (127);
	}
	if (access(path, X_OK) != 0)
	{
		print_error(prog, count, args[0], "Permission denied");
		free(path);
		return (126);
	}
	pid = fork();
	if (pid == -1)
	{
		perror(prog);
		free(path);
		return (1);
	}
	if (pid == 0)
	{
		execve(path, args, environ);
		perror(prog);
		free(path);
		_exit(126);
	}
	free(path);
	waitpid(pid, &wstatus, 0);
	if (WIFEXITED(wstatus))
		return (WEXITSTATUS(wstatus));
	if (WIFSIGNALED(wstatus))
		return (128 + WTERMSIG(wstatus));
	return (1);
}
