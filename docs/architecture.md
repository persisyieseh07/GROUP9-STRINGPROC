# STRINGPROC Compiler Architecture

## 1. Introduction

STRINGPROC is a mini-compiler implemented in C++17. It processes a source program written in the STRINGPROC language, performs lexical and syntax analysis, checks semantic correctness, generates intermediate code, applies basic optimisation, generates target instructions and executes them using a virtual machine.

The compiler is organised into a sequence of stages, with each stage responsible for a specific part of the compilation process.

## 2. Overall Compiler Architecture

The STRINGPROC compiler follows this pipeline:

```text
        STRINGPROC Source Code
                  |
                  v
          Lexical Analysis
               (Scanner)
                  |
                  v
           Syntax Analysis
               (Parser)
                  |
                  v
          Semantic Analysis
          (Symbol Table)
                  |
                  v
       Intermediate Code Generation
                  |
                  v
             Optimisation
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

## 3. Description of Compiler Components

### 3.1 Lexical Analysis (Scanner)

The scanner reads the source program character by character and groups characters into tokens.

It recognises:
- Keywords such as `string`, `int`, and `print`.
- Identifiers.
- Integer literals.
- String literals.
- Operators and punctuation.
- Built-in function names such as `length`, `substring`, and `compare`.

It also handles supported string escape sequences and reports lexical errors, including unterminated strings and invalid escape sequences.

**Main files:** `scanner.cpp` and `scanner.h`.

### 3.2 Syntax Analysis (Parser)

The parser receives tokens from the scanner and checks whether they follow the grammar rules of STRINGPROC.

It recognises supported language constructs, including:
- Variable declarations.
- Variable assignments.
- Print statements.
- Expressions.
- String concatenation.
- Built-in function calls.

The parser reports whether syntax analysis succeeds and provides the number of statements recognised.

**Main files:** `parser.cpp`, `parser.h`, and `ast.h`.

### 3.3 Semantic Analysis and Symbol Table

Semantic analysis checks whether parsed statements are meaningful according to the language's rules.

Its responsibilities include:
- Detecting duplicate variable declarations.
- Detecting the use of undeclared variables.
- Checking data types.
- Checking supported operations and built-in function usage.

The symbol table stores information about declared variables, including their names and types.

STRINGPROC currently supports string and integer types. The `+` operator supports string concatenation.

**Main files:** `semantic.cpp`, `semantic.h`, `symbol_table.cpp`, and `symbol_table.h`.

### 3.4 Intermediate Code Generation

After successful semantic analysis, the compiler translates the program into an intermediate representation using three-address code.

Temporary variables are used to represent intermediate expression results.

For example:

```text
t1 = first + second
string message
message = t1
PRINT message
```

This intermediate representation separates the source-language operations from the final virtual-machine instructions.

**Main files:** `ir.cpp` and `ir.h`.

### 3.5 Code Optimisation

The optimisation stage processes the intermediate instructions and performs basic optimisation.

The current implementation includes removal of self-assignments, where a variable is assigned its own existing value.

For example:

```text
x = x
```

Such an instruction can be removed because it does not change the variable's value.

**Main files:** `optimiser.cpp` and `optimiser.h`.

### 3.6 Target Code Generation

The target code generator translates the intermediate instructions into instructions understood by the STRINGPROC virtual machine.

Examples of generated instructions include:

- `PUSH_STRING`
- `PUSH_INT`
- `LOAD`
- `STORE`
- `CONCAT`
- `CALL_LENGTH`
- `CALL_SUBSTRING`
- `CALL_COMPARE`
- `PRINT`

**Main files:** `codegen.cpp` and `codegen.h`.

### 3.7 Virtual Machine

The virtual machine executes the generated instructions.

It uses a stack to process values and a variable store to maintain declared variables and their values.

It supports operations such as:
- Declaring variables.
- Loading and storing values.
- Concatenating strings.
- Executing built-in string functions.
- Printing results.

The virtual machine also reports execution errors, such as stack underflow and access to undefined variables.

**Main files:** `vm.cpp` and `vm.h`.

## 4. Program Execution Flow

The compiler driver coordinates the different stages.

The general execution process is:

1. Receive a STRINGPROC source file.
2. Scan the source code and generate tokens.
3. Parse the tokens and construct the program representation.
4. Perform semantic analysis.
5. Generate three-address intermediate code.
6. Apply the implemented optimisation.
7. Generate virtual-machine instructions.
8. Execute the instructions.
9. Display the program output.

If lexical, syntax or semantic errors are detected, compilation stops before the later stages are executed.

## 5. Error Handling

STRINGPROC provides error reporting at different stages of compilation.

| Stage | Example error |
|---|---|
| Lexical analysis | Unterminated string literal |
| Lexical analysis | Invalid escape sequence |
| Syntax analysis | Invalid statement structure |
| Semantic analysis | Undeclared variable |
| Semantic analysis | Duplicate declaration |
| Semantic analysis | Invalid type operation |
| Virtual machine | Invalid execution state |

Error handling prevents invalid programs from proceeding through the entire compilation pipeline.

## 6. Implementation Technologies

- **Programming language:** C++17
- **Build system:** Makefile
- **Version control:** Git and GitHub
- **Execution environment:** Ubuntu/WSL
- **Target execution model:** Stack-based virtual machine

## 7. Conclusion

The STRINGPROC architecture uses a modular compiler pipeline in which each component performs a distinct compilation task. This organisation makes the implementation easier to understand, test, maintain and extend.

The completed pipeline demonstrates the transformation of STRINGPROC source code into executable virtual-machine instructions and the production of program output.
