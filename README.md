# RSH — Rojan Shell

A lightweight Unix shell written in C, built from scratch
to explore Linux and operating system fundamentals.

## Features

- Buffered input and command tokenization
- Process execution using fork(), execvp() and waitpid()
- Built-in commands: cd and exit
- Function-pointer-based command dispatch
- Custom Linux utilities: mycat and myhead
- Command exit-status and error handling

## Building

```bash
mkdir -p build

gcc -std=c17 -Wall -Wextra \
    myshell/rsh.c \
    shell-components/line-reader/lineReader.c \
    shell-components/tokenizer/tokenize.c \
    shell-components/executor/runner.c \
    shell-components/builtins/builtins.c \
    -o build/rsh

./build/rsh
```

## Roadmap

- Automatic PATH initialization
- Improved command parsing and quoting
- Input/output redirection
- Pipelines
- Signal handling and job control
- Automated testing

## Contributing

RSH is an educational systems programming project.

Students and developers interested in C, Linux, and operating
systems are welcome to contribute, regardless of experience level.

Bug reports, discussions, code reviews, tests, and new features
are encouraged. For major changes, please open an issue first
so we can discuss the design together.

**Author:** Rojan Mahat

