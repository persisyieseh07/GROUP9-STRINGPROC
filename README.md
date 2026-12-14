# GROUP 9 — STRINGPROC Compiler

A mini-compiler for a string-oriented programming language, implemented in **C++17** as part of the CENP4111 compiler construction project at the University of Bamenda.

## 1. Project Overview

STRINGPROC translates source programs written in its string-oriented language through a series of compiler stages before executing the generated instructions on a virtual machine.

The compiler demonstrates the fundamental stages of compiler construction, from lexical analysis to target-code execution.

## 2. Compiler Architecture

The compiler follows this pipeline:

```text
Source Code
    |
    v
Lexical Analysis (Scanner)
    |
    v
Syntax Analysis (Parser)
    |
    v
Semantic Analysis and Symbol Table
    |
    v
Intermediate Code Generation
    |
    v
Code Optimisation
    |
    v
Target Code Generation
    |
    v
Virtual Machine
    |
    v
Program Output
```

For a detailed explanation, see [`docs/architecture.md`](docs/architecture.md).

## 3. Implemented Features

- Tokenisation of keywords, identifiers, literals and operators.
- String and integer declarations.
- Variable assignments.
- String concatenation using `+`.
- Print statements.
- Built-in string functions:
  - `length()`
  - `substring()`
  - `compare()`
- Syntax and semantic checking.
- Symbol table management.
- Three-address intermediate code generation.
- Basic self-assignment elimination.
- Virtual-machine target code generation.
- Stack-based virtual-machine execution.
- Lexical and semantic error reporting.

## 4. Technologies

- C++17
- GNU G++ compiler
- Make
- Git and GitHub
- Ubuntu / WSL

## 5. Requirements

To build and run STRINGPROC, you need:

- A C++ compiler supporting C++17.
- GNU Make.
- A Linux environment or WSL.

## 6. Building the Project

Clone the repository:

```bash
git clone https://github.com/persisyieseh07/GROUP9-STRINGPROC.git
```

Enter the project directory:

```bash
cd GROUP9-STRINGPROC
```

Build the compiler:

```bash
make clean
make
```

## 7. Running STRINGPROC

Run the compiler with a source file:

```bash
./stringproc tests/valid/basic_strings.sp
```

The program displays the results of the compilation stages, including scanning, parsing, semantic analysis, intermediate code generation, optimisation, target-code generation and virtual-machine execution.

## 8. Testing

Run the valid demonstration program:

```bash
./stringproc tests/valid/basic_strings.sp
```

Test invalid programs:

```bash
./stringproc tests/invalid/undeclared_variable.sp
./stringproc tests/invalid/duplicate_variable.sp
./stringproc tests/invalid/wrong_type.sp
./stringproc tests/invalid/unterminated_string.sp
./stringproc tests/invalid/invalid_escape.sp
```

These test cases demonstrate the compiler's handling of valid input and selected lexical and semantic errors.

## 9. Repository Structure

```text
GROUP9-STRINGPROC/
├── docs/
│   └── architecture.md
├── examples/
├── report/
├── src/
│   ├── scanner.cpp
│   ├── parser.cpp
│   ├── semantic.cpp
│   ├── symbol_table.cpp
│   ├── ir.cpp
│   ├── optimiser.cpp
│   ├── codegen.cpp
│   ├── vm.cpp
│   └── main.cpp
├── tests/
│   ├── valid/
│   └── invalid/
├── CONTRIBUTIONS.md
├── Makefile
└── README.md
```

## 10. Project Status

The compiler currently demonstrates an end-to-end compilation and execution pipeline for its implemented language features.

Some advanced compiler features remain outside the current implementation and may be considered for future development.

## 11. Contributors

See [`CONTRIBUTIONS.md`](CONTRIBUTIONS.md) for the group's contribution record.# GROUP9-STRINGPROC
Group 9 String-Oriented Programming Language Compiler
