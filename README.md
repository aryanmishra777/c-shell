<p align="center">
  <img src="https://raw.githubusercontent.com/PKief/vscode-material-icon-theme/ec559a9f6bfd399b82bb44393651661b08aaf7ba/icons/folder-markdown-open.svg" width="20%" alt="Custom Shell Logo">
</p>
<p align="center">
    <h1 align="center"><code>❯ Custom Shell</code></h1>
</p>
<p align="center">
    <em>A feature-rich custom shell implementation in C</em>
</p>
<p align="center">
	<!-- local repository, no metadata badges. --></p>
<p align="center">
		<em>Built with the tools and technologies:</em>
</p>
<p align="center">
	<img src="https://img.shields.io/badge/C-A8B9CC.svg?style=default&logo=C&logoColor=black" alt="C">
</p>

<br>

#####  Table of Contents

- [Overview](#-overview)
- [Features](#-features)
- [Repository Structure](#-repository-structure)
- [Modules](#-modules)
- [Getting Started](#-getting-started)
    - [Prerequisites](#-prerequisites)
    - [Installation](#-installation)
    - [Usage](#-usage)
    - [Tests](#-tests)
- [Project Roadmap](#-project-roadmap)
- [Contributing](#-contributing)
- [License](#-license)
- [Acknowledgments](#-acknowledgments)

---

##  Overview

This project implements a custom shell in C, providing a rich set of features including basic system calls, process management, file operations, I/O redirection, piping, and more. It's designed to mimic and extend the functionality of standard Unix shells, offering a platform for learning about operating systems and shell implementations.

---

##  Features

- Custom prompt display with username, system name, and current directory
- Basic commands: hop (cd), reveal (ls), log (history), proclore (process info)
- Advanced file operations: seek (file search)
- Process management: background processes, fg, bg commands
- I/O redirection and piping
- Signal handling (Ctrl+C, Ctrl+D, Ctrl+Z)
- Custom configuration file (.myshrc) support
- Networking capabilities: iMan (fetch man pages from the internet)
- Bonus features: Neonate command

---

##  Repository Structure

```sh
└── /
    ├── activities.c
    ├── activities.h
    ├── fg_bg.c
    ├── fg_bg.h
    ├── hop.c
    ├── hop.h
    ├── iman.c
    ├── iman.h
    ├── log.c
    ├── log.h
    ├── main.c
    ├── makefile
    ├── neonate.c
    ├── neonate.h
    ├── ping.c
    ├── ping.h
    ├── proclore.c
    ├── proclore.h
    ├── reveal.c
    ├── reveal.h
    ├── seek.c
    ├── seek.h
    ├── shell.c
    ├── shell.h
    ├── system_commands.c
    └── system_commands.h
```

---

##  Modules

<details closed><summary>Core Modules</summary>

| File | Summary |
| --- | --- |
| [main.c](main.c) | Entry point of the shell program |
| [shell.c](shell.c) | Core shell functionality implementation |
| [shell.h](shell.h) | Header file for shell functions and structures |

</details>

<details closed><summary>Command Modules</summary>

| File | Summary |
| --- | --- |
| [hop.c](hop.c) | Implementation of the 'hop' (cd) command |
| [reveal.c](reveal.c) | Implementation of the 'reveal' (ls) command |
| [log.c](log.c) | Implementation of the 'log' (history) command |
| [proclore.c](proclore.c) | Implementation of the 'proclore' (process info) command |
| [seek.c](seek.c) | Implementation of the 'seek' (file search) command |
| [iman.c](iman.c) | Implementation of the 'iMan' (internet man pages) command |
| [neonate.c](neonate.c) | Implementation of the 'neonate' command (bonus) |

</details>

<details closed><summary>Process Management Modules</summary>

| File | Summary |
| --- | --- |
| [activities.c](activities.c) | Handles listing of running processes |
| [fg_bg.c](fg_bg.c) | Implements foreground and background process management |
| [ping.c](ping.c) | Implements the 'ping' command for sending signals to processes |
| [system_commands.c](system_commands.c) | Handles execution of system commands |

</details>

---

##  Getting Started

###  Prerequisites

- GCC Compiler
- Make utility
- Linux-based operating system (tested on Ubuntu 24.04)

###  Installation

1. Clone the repository:
```sh
❯ git clone https://github.com/OSN-Monsoon-2024/mini-project-1-aryanmishra777.git
```

2. Navigate to the project directory:
```sh
❯ cd mini-project-1-aryanmishra777
```

3. Compile the project:
```sh
❯ make
```

###  Usage

To run the shell, execute the following command:

```sh
❯ ./shell
```

Once in the shell, you can use various built-in commands and system commands. Type 'help' for a list of available commands.

###  Tests

This project doesn't include a formal test suite. However, you can test different functionalities manually by running various commands within the shell.

---

##  Project Roadmap

- [X] Implement basic shell functionality
- [X] Add custom commands (hop, reveal, log, proclore, seek)
- [X] Implement I/O redirection and piping
- [X] Add process management features (bg, fg, activities)
- [X] Implement signal handling
- [X] Add networking capability (iMan)
- [ ] Improve error handling and edge cases
- [ ] Enhance performance for large directories and complex commands
- [ ] Add more advanced features (auto-completion, command suggestions)

---

##  Acknowledgments

- This project was developed as part of an operating systems course.
- Many AI tools such as Claude and ChatGPT were used for debugging purpose as well as generating skeleton codes sometimes.

---
