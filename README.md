# Hydro Compiler

A simple compiler written in C++ that compiles `.hy` source files to x86-64 assembly and produces executable binaries for Linux.

## Overview

Hydro is a minimalist compiler that demonstrates the basics of compilation: tokenization, code generation, assembly, and linking. Currently, it supports a very limited subset of language features, making it an excellent educational project for understanding compiler construction.

## Features

- **Tokenization**: Lexical analysis of source code
- **Code Generation**: Generates x86-64 assembly (NASM syntax)
- **Automatic Assembly**: Uses NASM to assemble the generated code
- **Automatic Linking**: Uses LD to create the final executable

## Currently Supported Syntax

The compiler currently recognizes:
- `return` statements
- Integer literals
- Semicolons (statement terminators)

### Example Program

```
return 12;
```

This program will exit with status code 12.

## Requirements

- C++ compiler with C++17 support (g++, clang++)
- NASM (Netwide Assembler)
- LD (GNU Linker)
- Linux operating system (uses Linux syscalls)

### Installing Dependencies

**Ubuntu/Debian:**
```bash
sudo apt-get install build-essential nasm
```

**Arch Linux:**
```bash
sudo pacman -S base-devel nasm
```

**Fedora:**
```bash
sudo dnf install gcc-c++ nasm
```

## Building the Compiler

```bash
g++ -std=c++17 hydro.cpp -o hydro
```

Or with optimizations:
```bash
g++ -std=c++17 -O2 hydro.cpp -o hydro
```

## Usage

```bash
./hydro <input.hy>
```

### Example

1. Create a source file `test.hy`:
```
return 42;
```

2. Compile it:
```bash
./hydro test.hy
```

3. Run the generated executable:
```bash
./output
```

4. Check the exit code:
```bash
echo $?
```

## How It Works

1. **Tokenization**: The source code is broken down into tokens (keywords, literals, symbols)
2. **Code Generation**: Tokens are transformed into x86-64 assembly code
3. **Assembly**: NASM assembles the `.asm` file into an object file (`.o`)
4. **Linking**: LD links the object file into an executable

### Generated Files

- `output.asm` - Generated assembly code
- `output.o` - Assembled object file
- `output` - Final executable binary

## Current Limitations

- Only supports `return <integer>;` statements
- No variables, functions, or control flow
- No arithmetic operations
- No type system beyond integer literals
- Linux-only (uses Linux syscalls)

## Roadmap

Potential future enhancements:
- [ ] Arithmetic expressions (`+`, `-`, `*`, `/`)
- [ ] Variables and assignments
- [ ] Multiple statements
- [ ] Control flow (if/else, loops)
- [ ] Functions
- [ ] Type system
- [ ] Better error messages with line numbers
- [ ] Optimization passes

## Project Structure

```
.
├── hydro.cpp          # Main compiler source code
├── hydro              # Compiled hydro binary (after build)
├── test.hy            # Example source file
├── output.asm         # Generated assembly (after compilation)
├── output.o           # Object file (after compilation)
└── output             # Final executable (after compilation)
```

## Exit Codes

The compiler uses standard exit codes:
- `0` (EXIT_SUCCESS) - Compilation successful
- `1` (EXIT_FAILURE) - Compilation failed (syntax error, file not found, etc.)

## Contributing

This is a learning project. Feel free to fork and experiment!

## Acknowledgments

Built as an educational compiler project to understand the fundamentals of compilation.

Following this tutorial

https://youtube.com/playlist?list=PLUDlas_Zy_qC7c5tCgTMYq2idyyT241qs&si=VdvYDiI9bzExjTX7
