# HAMNEHAN

**A modular, portable software environment written in C.**

HAMNEHAN is an experimental software environment designed to provide a modular foundation for building portable system-level applications and tools.

It explores a hybrid architecture in which independent components communicate through well-defined interfaces, keeping the core separate from platform-specific implementations.

HAMNEHAN is designed to evolve into a more advanced and capable software environment over time.

## Features

- **Modular Architecture:** Independent components with clearly defined interfaces.
- **Platform Abstraction:** Separation of core functionality from operating-system-specific implementations.
- **Lightweight:** Written in C11 with a focus on simplicity and efficiency.
- **Offline-first:** Designed to work without requiring an internet connection.
- **Extensible:** A foundation for future services, tools, and applications.
- **Interactive Shell:** A command-line interface for interacting with the environment.

## Requirements

- Linux (current platform backend)
- GCC or Clang
- GNU Make

## Installation

Clone the repository:

```bash
git clone https://github.com/arashmrmra/HAMNEHAN.git
cd HAMNEHAN
```

## Build

Build the project using GNU Make:

```bash
make
```

Run HAMNEHAN:

```bash
./hamnehan
```

## Shell

HAMNEHAN provides an interactive command-line shell for communicating with its environment.

The shell is designed to provide a simple interface for executing built-in commands and interacting with future system components.

### Example Session

The following is an illustrative example of a HAMNEHAN shell session:

```text
This is HAMNEHAN
HAMNEHAN v0.3.1-alpha.1

; help
Available commands:
  help
  version
  echo
  exit
  cowsay

; version
HAMNEHAN v0.3.1-alpha.1

; echo hello world
hello world

; cowsay hello world 

^__^
(oo)  hello world
(__) /

; exit
```

*Note: This session illustrates the intended command interaction. Exact prompts, formatting, version information, and command output may differ between versions.*

### Available Commands

| Command | Description |
|---|---|
| `help` | Display available commands |
| `echo` | Print text |
| `version` | Display version information |
| `cowsay` | Display a message |
| `exit` | Exit HAMNEHAN |

## Architecture

HAMNEHAN follows a modular, layered architecture.

```text
+--------------------------------------+
|             Applications             |
|                                      |
|       Shell / HamnehanLang / Tools   |
+--------------------------------------+
|              HAMNEHAN Core           |
|                                      |
|       Types / Errors / Services      |
+--------------------------------------+
|          Platform Interface          |
|                                      |
|          Linux / Windows             |
+--------------------------------------+
```

### Platform Interface

The Platform Interface separates operating-system-specific functionality from the core.

It provides a consistent interface through which the core can communicate with platform-specific implementations.

Linux is the current backend. Additional platforms are part of the long-term development direction.

### HAMNEHAN Core

The core contains shared types, error handling, and platform-independent functionality.

Its purpose is to provide a stable foundation for independent components.

### Applications

The application layer contains user-facing functionality, including the shell, tools, and planned language runtime components.

## Technology

| Component | Technology |
|---|---|
| Programming Language | C |
| Language Standard | C11 |
| Build System | GNU Make |
| Compilers | GCC / Clang |
| Current Platform | Linux |

## Testing

HAMNEHAN is intended to use automated tests to improve reliability and verify component behavior.

If the test target is available in the current checkout, run:

```bash
make test
```

Clean generated build files:

```bash
make clean
```

## Future Development

HAMNEHAN is an evolving project with long-term plans for continuous improvement and expansion.

The goal is to transform HAMNEHAN into a more advanced, capable, and flexible software environment.

Planned improvements include:

- **Platform Support:** Adding support for additional operating systems, including Windows.
- **Advanced Shell:** Introducing more advanced command-line functionality.
- **System Services:** Developing additional built-in services and capabilities.
- **Applications and Tools:** Expanding the environment with new tools and applications.
- **HamnehanLang:** Developing language runtime capabilities and programming tools.
- **Modularity:** Improving component communication and extensibility.
- **Performance:** Improving efficiency, reliability, and portability.
- **Developer Experience:** Providing better APIs and documentation.

These plans represent the long-term direction of the project. Features will be introduced gradually as development progresses.

**HAMNEHAN is built to evolve. It is not intended to remain limited to its current capabilities, but to grow into a more complete and powerful software environment over time.**

## Project Status

**Early Development — Experimental**

HAMNEHAN is actively under development.

Current development priorities include:

- Establishing a stable core architecture.
- Improving the platform abstraction layer.
- Expanding shell functionality.
- Improving testing and reliability.
- Preparing the foundation for future applications and services.

Some features described in the architecture and future development sections are planned and may not yet be implemented.

## Contributing

Contributions, ideas, bug reports, and discussions are welcome.

To contribute:

1. Fork the repository.
2. Create a feature branch.
3. Implement your changes.
4. Test your changes.
5. Submit a Pull Request.

Please discuss significant architectural changes before submitting major modifications.

## License

HAMNEHAN is licensed under the **GNU General Public License v3.0 only (GPL-3.0-only)**.

See the [LICENSE](LICENSE) file for the complete license text.
