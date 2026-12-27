#include "main.h"

/**
 * get_env_value - gets the value of an environment variable
 * @name: name of the variable
 *
 * Return: pointer to the value inside environ, or NULL if not found
 */
char *get_env_value(const char *name)
{
	size_t len = strlen(name);
	int i;

	if (environ == NULL)
		return (NULL);
	for (i = 0; environ[i] != NULL; i++)
	{
		if (strncmp(environ[i], name, len) == 0 && environ[i][len] == '=')
			return (environ[i] + len + 1);
	}
	return (NULL);
}

/**
 * build_path - joins a directory and a command name
 * @dir: the directory (may be empty, meaning the current directory)
 * @dir_len: length of the directory part
 * @cmd: the command name
 *
 * Return: newly allocated full path, or NULL on failure
 */
static char *build_path(const char *dir, size_t dir_len, const char *cmd)
{
	char *full;
	size_t cmd_len = strlen(cmd);

	if (dir_len == 0)
	{
		dir = ".";
		dir_len = 1;
	}
	full = malloc(dir_len + cmd_len + 2);
	if (full == NULL)
		return (NULL);
	memcpy(full, dir, dir_len);
	full[dir_len] = '/';
	memcpy(full + dir_len + 1, cmd, cmd_len + 1);
	return (full);
}

/**
 * find_path - finds the full path of a command
 * @cmd: the command typed by the user
 *
 * Return: newly allocated path of an existing file, or NULL if not found
 */
char *find_path(char *cmd)
{
	char *path, *start, *end, *full;
	struct stat st;

	if (strchr(cmd, '/') != NULL)
	{
		if (stat(cmd, &st) == 0)
			return (strdup(cmd));
		return (NULL);
	}
	path = get_env_value("PATH");
	if (path == NULL || *path == '\0')
		return (NULL);
	start = path;
	while (1)
	{
		end = strchr(start, ':');
		full = build_path(start, end ? (size_t)(end - start) : strlen(start),
				  cmd);
		if (full == NULL)
			return (NULL);
		if (stat(full, &st) == 0 && S_ISREG(st.st_mode))
			return (full);
		free(full);
		if (end == NULL)
			break;
		start = end + 1;
	}
	return (NULL);
}
