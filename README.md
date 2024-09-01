# Mini Project 1 - Custom Shell Program PART - A

## Overview

This project is a custom shell-like program written in C that allows users to navigate directories, manage processes, log commands, and execute system commands. The shell integrates multiple functionalities such as searching for files or directories, viewing process information, and color-coded directory listings.

## Features

- **Directory Navigation (hop)**: Allows users to jump between directories, including returning to the last directory.
- **Command Logging (log)**: Logs user commands for reference, with a maximum log size.
- **Process Information (proclore)**: Retrieves and displays detailed information about running processes.
- **File and Directory Listing (reveal)**: Displays files and directories with color-coded output based on type.
- **File/Directory Search (seek)**: Searches for files or directories within a specified path.
- **Shell Management (shell)**: Provides an interactive shell prompt that integrates all features.
- **System Command Execution (system_commands)**: Manages the execution of system commands, including background processes.

## Usage

To compile and run the shell program:

1. Compile the code using the provided `makefile`:
    ```sh
    make
    ```

2. Run the shell:
    ```sh
    ./shell
    ```

3. Use the shell commands as you would in a typical shell environment. Example commands:
    ```sh
    hop /path/to/directory
    log
    proclore 1234
    reveal
    seek filename
    ```

## Assumptions

### hop.c
- Assumes that the directory paths provided by the user are valid and accessible.
- Assumes that any single quotes in the arguments are correctly used and will be stripped before processing.

### log.c
- Assumes there is a fixed maximum size for the command log (`MAX_LOG_SIZE`), and the log will rarely reach this limit.
- Assumes commands are simple strings that fit within the allocated memory.

### main.c
- Assumes that the `getcwd` function will always successfully retrieve the home directory path.
- Assumes valid user input in response to prompts.

### proclore.c
- Assumes valid Process IDs (PIDs) are provided and that the `/proc` filesystem is accessible.
- Assumes the required permissions to read process information.

### reveal.c
- Assumes valid file paths and that the user has permissions to access directory or file information.
- Assumes the presence of a terminal that supports color-coded output.

### seek.c
- Assumes correct usage of command-line flags.
- Assumes directories and files being searched are readable by the user.

### shell.c
- Assumes all integrated modules (e.g., `hop`, `log`, etc.) function as expected.
- Assumes the user has the necessary permissions for the operations being performed.

### system_commands.c
- Assumes system commands are valid and available on the system.
- Assumes background processes will be correctly managed and terminated when needed.

## Chatgpt Links

This is my chat with chatgpt which was used for debugging purposes[ChatGPT](https://chatgpt.com/share/12e979fd-edd7-4c41-bb3d-74f8be150207)


