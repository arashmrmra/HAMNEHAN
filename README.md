# HAMNEHAN

**A modular, portable software environment written in C.**

HAMNEHAN is an experimental software environment designed to provide a modular foundation for building portable system-level applications and tools.

It separates platform-specific functionality from the core, allowing independent components to communicate through well-defined interfaces.

HAMNEHAN aims to evolve into a flexible and capable software environment while maintaining simplicity, portability, and maintainability.

## Features

- **Modular Architecture:** Independent components with clear interfaces.
- **Platform Abstraction:** Separation between core functionality and operating-system-specific implementations.
- **Lightweight:** Written in C11 with minimal external dependencies.
- **Offline-first:** Designed to operate without requiring network connectivity.
- **Extensible:** Designed to support future services, tools, and applications.
- **Built-in Shell:** Provides a command-line interface for interacting with HAMNEHAN.
- **Testing Framework:** Includes unit tests and integration tests.

## Requirements

To build HAMNEHAN, you need:

- Linux (currently supported platform backend)
- GCC or Clang
- GNU Make

## Getting Started

### 1. Clone the Repository

```bash
git clone https://github.com/arashmrmra/HAMNEHAN
cd HAMNEHAN
```

### 2. Build

Compile HAMNEHAN using GNU Make:

```bash
make
```

After a successful build, the executable will be available in the project root:

```bash
./hamnehan
```

### 3. Start HAMNEHAN

Run the executable:

```bash
./hamnehan
```

You can now interact with the HAMNEHAN environment through its command-line shell.

## Usage

HAMNEHAN currently provides a basic command-line interface.

### Available Commands

| Command | Description |
|---|---|
| `help` | Display available commands |
| `echo` | Print text to the terminal |
| `version` | Display HAMNEHAN version |
| `cowsay` | Display a message in a text bubble |
| `exit` | Exit the environment |

### Examples

Display available commands:

```text
help
```

Print a message:

```text
echo Hello from HAMNEHAN!
```

Display version information:

```text
version
```

Display a message using cowsay:

```text
cowsay Welcome to HAMNEHAN!
```

Exit HAMNEHAN:

```text
exit
```

## Testing

HAMNEHAN includes a lightweight testing framework written in C, without requiring external testing libraries.

The test suite covers core functionality, commands, shell behavior, and the Linux platform implementation.

### Run All Tests

```bash
make test
```

This command:

1. Builds the main executable.
2. Compiles individual test programs.
3. Runs unit tests.
4. Runs integration tests against the actual executable.
5. Reports whether all tests passed.

### Run Individual Tests

```bash
make build/tests/test_command
./build/tests/test_command
```

```bash
make build/tests/test_shell
./build/tests/test_shell
```

### Run Integration Tests

```bash
sh tests/integration_test.sh ./hamnehan
```

### Clean Build Files

```bash
make clean
```

To rebuild from scratch:

```bash
make clean
make
```

## Architecture

HAMNEHAN follows a layered and modular architecture.

```text
+--------------------------------------+
|             Applications             |
|       Shell / HamnehanLang / Tools   |
+--------------------------------------+
|              HAMNEHAN Core           |
|       Types / Errors / Services      |
+--------------------------------------+
|          Platform Interface          |
|          Linux / Windows             |
+--------------------------------------+
```

### Platform Interface

Provides an abstraction between the core and the underlying operating system.

Platform-specific implementations are responsible for handling operating-system-dependent operations.

### HAMNEHAN Core

Contains platform-independent functionality, shared types, errors, and system interfaces.

### Applications

Provides user-facing tools and applications, including the shell and future language runtime components.

## Technology

| Component | Technology |
|---|---|
| Primary Language | C |
| C Standard | C11 |
| Build System | GNU Make |
| Compilers | GCC / Clang |
| Testing | Custom C Testing Framework |
| Current Backend | Linux |

## Future Development

HAMNEHAN is an evolving project with long-term plans for continuous improvement and expansion.

The goal is to transform HAMNEHAN into a more advanced, capable, and flexible software environment.

Planned improvements include:

- **Platform Support:** Adding support for additional operating systems, including Windows.
- **Advanced Shell:** Introducing more
