# myShell

A simple Unix shell written in C, built from scratch.

## Features

- **Print prompt** — displays `$` and waits for input
- **echo** — prints arguments to stdout
- **exit** — terminates the shell
- **type** — identifies if a command is a builtin or not found
- **cd** — changes the current directory
- **External commands** — runs any system command (ls, pwd, cat, etc.) using `fork` and `execvp`

## Build & Run

```bash
gcc -o shell main.c
./shell
```

## Usage

```bash
$ echo hello world
hello world
$ type echo
echo is a shell builtin
$ ls
$ cd ..
$ exit
```

## How it works

The shell reads user input in a loop, parses the command, and either handles it as a builtin or forks a child process to execute it using `execvp`.
