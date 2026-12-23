# Shell Project

This is a minimalistic shell I built to show what I can do with string management, processes, dynamic memory and general C programming conventions. It's also a way to look in depth at how the Linux shell works. I followed the [CodeCrafters "Build Your Own Shell"](https://codecrafters.io/challenges/shell) challenge as the specification for the behavior of the shell.

## Built-in commands

Four built-ins are in scope:

- `cd`
- `echo`
- `pwd`
- `type`

The shell can also run external programs by searching through `PATH`.

## Scope

V1 focuses on the fundamentals: string management, dynamic memory, processes, the Unix API and directory navigation. Lexical analysis, advanced parsing, pipelines and redirections are not supported yet. Those are the scope for V2.

## Build and run

You need a Linux (or other POSIX) system with `gcc`, `make` and the GNU Readline development library (used for line editing, history and arrow-key support).

```sh
sudo apt install libreadline-dev     # Debian/Ubuntu
sudo dnf install readline-devel      # Fedora
sudo pacman -S readline              # Arch
```

```sh
make        # build, the executable ends up in out/main
make run    # build if needed and start the shell
make clean  # delete the out/ directory
```

## Usage

The shell works like a classic bash shell: you type a command, press enter and get the result. If the home directory isn't available, the program ends with an error. Otherwise it keeps looping indefinitely until you type `exit`.

## What I learned

- `fork()` and `execvp()`: how a shell starts external programs. The child process is created with `fork()`, replaced by the program with `execvp()`, and the parent waits for it to finish.
- Allocating and managing strings and arrays of strings, like the input buffer and the `argv` array passed to commands.
- Using the Unix API directly: processes, the file system, directories and `PATH` lookup.
- Basic lexing of user input, splitting a line into a command and its arguments.
- Error handling in C with `errno` and `perror`.
- Better C practices, like checking return values, freeing allocated memory and compiling with warnings on.