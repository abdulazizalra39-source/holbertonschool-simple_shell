#include "main.h"

/**
 * count_tokens - counts the words in a line
 * @line: the line to inspect
 *
 * Return: number of words
 */
static size_t count_tokens(const char *line)
{
	size_t n = 0;
	int in_word = 0;

	while (*line)
	{
		if (strchr(DELIMS, *line))
			in_word = 0;
		else if (!in_word)
		{
			in_word = 1;
			n++;
		}
		line++;
	}
	return (n);
}

/**
 * split_line - splits a line into a NULL terminated array of words
 * @line: the line to split (it is modified)
 *
 * Return: the array of words, or NULL on failure
 */
char **split_line(char *line)
{
	char **args, *tok;
	size_t n, i = 0;

	n = count_tokens(line);
	args = malloc(sizeof(char *) * (n + 1));
	if (args == NULL)
		return (NULL);
	tok = strtok(line, DELIMS);
	while (tok != NULL && i < n)
	{
		args[i++] = tok;
		tok = strtok(NULL, DELIMS);
	}
	args[i] = NULL;
	return (args);
}

/**
 * free_args - frees an array returned by split_line
 * @args: the array (its words belong to the line buffer)
 */
void free_args(char **args)
{
	free(args);
}
