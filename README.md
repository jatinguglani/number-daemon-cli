# Number Daemon and CLI (C++)

## Overview
This project implements a C++ daemon and a command-line interface (CLI)
that communicate using Unix domain sockets.

The daemon maintains an in-memory collection of positive integers along
with their insertion timestamps (Unix time). The CLI provides a simple
menu-driven interface to insert, delete, print, and clear numbers.

The system supports multiple simultaneous CLI invocations and performs
all operations in a safe and controlled manner.

## Design and Technology Choices

### IPC Mechanism
Unix domain sockets are used for inter-process communication between the
daemon and CLI. This choice provides efficient local IPC without network
overhead, supports multiple client connections, and integrates naturally
with standard POSIX system calls (`socket`, `bind`, `listen`, `accept`,
`read`, `write`).

### Data Structure
The daemon uses `std::map<int, time_t>` to store numbers and their insertion
timestamps. This choice ensures:
- Automatic sorting of numbers in ascending order
- Fast lookup for duplicate detection and deletion
- Simple association of each number with its timestamp

### Concurrency Model
The daemon follows a single-threaded, blocking I/O model. Incoming client
connections are accepted sequentially. Unix domain sockets internally
queue connections, allowing multiple CLI instances to interact with the
daemon safely without additional synchronization complexity.

## Build Instructions

- Compiler: `g++`
- Language Standard: C++17
- OS: Linux (tested on Ubuntu via WSL)

To build the daemon and CLI, run the following command from the project
root directory:

```bash
make