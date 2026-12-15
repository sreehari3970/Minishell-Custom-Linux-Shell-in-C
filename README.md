# Minishell-Custom-Linux-Shell-in-C
Custom Linux shell in C with pipes, signal handling, job control (fg/bg/jobs) and a customizable prompt.
# 🐚 Minishell: A Command-Line Shell in C

![Language](https://img.shields.io/badge/language-C-blue) ![Platform](https://img.shields.io/badge/platform-Linux-lightgrey)

A custom Linux shell written in C using POSIX system calls. It runs external commands, supports multi-stage pipes, handles Ctrl+C and Ctrl+Z, and manages stopped and background jobs.

## ✨ Features

- Colored prompt that can be changed at runtime with `PS1=`
- External commands checked against a list loaded from `external_cmd.txt`
- Pipelines with any number of stages (`cmd1 | cmd2 | cmd3`)
- Builtins: `cd`, `pwd`, `exit`, `echo $$`, `echo $?`, `echo $SHELL`, `jobs`, `fg`, `bg`
- Ctrl+C to interrupt and Ctrl+Z to suspend a running command
- Job control using a linked list, with finished background jobs removed automatically
- Error message for unknown commands

## 📁 Project Structure

| File | Description |
|---|---|
| `main.c` | Entry point; clears the screen and starts the shell |
| `minishell.h` | Constants, colors, job structure and prototypes |
| `scan_input.c` | Input loop, prompt handling and signal handler |
| `commands.c` | Command parsing, classification, builtins and pipe execution |
| `linked_list_operations.c` | Job list functions |
| `external_cmd.txt` | List of supported external commands, one per line |

## 🛠️ Build

```bash
gcc main.c scan_input.c commands.c linked_list_operations.c -o minishell
```

## 🚀 Usage

Run the shell from the folder containing `external_cmd.txt`:

```bash
./minishell
```

```text
minishell$: ls -l
minishell$: ps | grep minishell | wc -l
minishell$: PS1=myshell>
myshell>pwd
myshell>echo $?
```

## ⚙️ How It Works

1. At startup, the shell loads the command names from `external_cmd.txt`.
2. It reads a line and takes the first word as the command.
3. Builtins run inside the shell itself so changes such as `cd` last.
4. External commands run in a child process created with `fork()` and `execvp()`.
5. For pipelines, each stage runs in its own child process and `pipe()` and `dup2()` connect one stage's output to the next one's input.
6. Ctrl+Z stores the stopped process in a linked list, and `fg` and `bg` resume it.

| Key / Command | Action |
|---|---|
| Ctrl+C | Stop the running command |
| Ctrl+Z | Suspend the running command |
| `jobs` | List suspended jobs |
| `fg` | Resume the latest job in the foreground |
| `bg` | Resume the latest job in the background |

## 🔭 Scope and Future Work

- Only the builtins listed above are implemented
- Only commands listed in `external_cmd.txt` can be run
- Input and output redirection (`<`, `>`) is not supported
