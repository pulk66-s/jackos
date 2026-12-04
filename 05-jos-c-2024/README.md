# JOS language interpreter (2024)

Not a kernel: a small interpreter for a C-like toy language, written in C over a few
days in August 2024 as a possible scripting language for JackOS. It runs as a normal
Linux program.

## Features

- Hand-written parser-combinator front end (`src/front/parser`) producing an IR tree
  (`JOS_IR_node_t`)
- Integer literals, nested binary operations (`+ - * /`), identifiers
- Typed variable declarations, function definitions with typed parameters and a
  body in braces, `return`, function calls
- Evaluator (`src/calc`) with an environment for variables and callables
- REPL that reads one statement per line from the terminal (`> ` prompt, `q` or
  end of input to quit), from a pipe, or from a file given as argument; with
  `DEBUG=1` it prints the IR as JSON-like output and builds with AddressSanitizer

## Build and run

Requires `gcc` and `make`.

```sh
make             # builds ./jos
./jos            # interactive
./jos file.jos   # runs a file, one statement per line
printf 'int a = 1 + 2 * 3\na\n' | ./jos    # prints 0 (declaration) then 7
make DEBUG=1     # debug build with -g3 and -fsanitize=address
make fclean
```

Example session:

```text
> int add(int x, int y) { return x + y; }
0
> add(2, 3)
5
```

The `testing` target refers to a `tests/` folder that is not in the repository.

## Status

Experiment. Arithmetic, variables, function definitions and calls work. Two bugs
were fixed after the fact: the environment kept pointers to names owned by the
parsed line, which was freed after each line (use-after-free, then a double free on
exit), and end of input was reported as an error. The parser still leaks memory
on each line, so a `DEBUG=1` build ends with a LeakSanitizer report (silence it with
`ASAN_OPTIONS=detect_leaks=0`).
