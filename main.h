#ifndef MAIN_H
#define MAIN_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>

extern char **environ;

#define DELIMS " \t\r\n"

char **split_line(char *line);
void free_args(char **args);
char *get_env_value(const char *name);
char *find_path(char *cmd);
int run_command(char **args, char *prog, unsigned long count, int status);
int handle_builtin(char **args, char *line, int status);
void print_env(void);
void print_error(char *prog, unsigned long count, char *cmd, char *msg);

#endif
