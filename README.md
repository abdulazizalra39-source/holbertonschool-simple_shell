# Simple Shell (`hsh`)

A simple UNIX command line interpreter written in C, as part of Holberton School.
It reads commands from standard input, finds them in the `PATH` and runs them
with `fork` and `execve`, like a minimal version of `/bin/sh`.

## Compilation

```sh
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 *.c -o hsh
```

## Usage

Interactive mode (prints the prompt `($) `):

```sh
$ ./hsh
($) /bin/ls
AUTHORS  README.md  builtins.c  execute.c  hsh  main.c  main.h  path.c  split.c
($) ls -l /tmp
($) exit
$
```

Non-interactive mode:

```sh
$ echo "/bin/ls" | ./hsh
$ cat commands.txt | ./hsh
```

## Features

- Runs commands given with a full path (`/bin/ls`) or found in the `PATH` (`ls`)
- Handles command lines with arguments (`ls -l /tmp`)
- Does not call `fork` when the command does not exist
- Handles the end of file condition (`Ctrl+D`)
- Built-ins:
  - `exit`: exits the shell with the status of the last command
  - `env`: prints the current environment
- Error messages use the same format as `sh`, with the shell's `argv[0]`:

```sh
$ echo "qwerty" | ./hsh
./hsh: 1: qwerty: not found
```

## Exit status

| Situation | Status |
|-----------|--------|
| Command not found | 127 |
| Permission denied | 126 |
| Otherwise | exit status of the last command |

## Files

| File | Description |
|------|-------------|
| `main.h` | Header file with all prototypes |
| `main.c` | Main loop: prompt, read, run |
| `split.c` | Splits a line into words |
| `path.c` | Reads `PATH` and finds commands |
| `execute.c` | Runs commands with `fork`/`execve`, prints errors |
| `builtins.c` | `exit` and `env` built-ins |
| `man_1_simple_shell` | Manual page |
| `AUTHORS` | Contributors |

## Manual

```sh
man ./man_1_simple_shell
```

## Authors

See the [AUTHORS](AUTHORS) file.
