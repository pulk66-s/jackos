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
- Interactive REPL (`> ` prompt, `q` to quit); with `DEBUG=1` it prints the IR as
  JSON-like output and builds with AddressSanitizer

## Build and run

Requires `gcc` and `make`.

```sh
make             # builds ./jos
./jos
make DEBUG=1     # debug build with -g3 and -fsanitize=address
```

The `testing` target refers to a `tests/` folder that is not in the repository.

## Status

Experiment. Expression evaluation works; the commit log mentions a remaining crash
on function calls.
