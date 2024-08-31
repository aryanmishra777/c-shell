#include "shell.h"
#include "hop.h"
#include "log.h"
#include "proclore.h"
#include "reveal.h"
#include "seek.h"
#include "system_commands.h"
#include <limits.h>
#include <pwd.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>

void display_prompt(char *home_dir) {
    char cwd[PATH_MAX];
    char *username = getpwuid(getuid())->pw_name;
    char hostname[HOST_NAME_MAX];

    gethostname(hostname, sizeof(hostname));
    getcwd(cwd, sizeof(cwd));

    // Display the prompt
    if (strstr(cwd, home_dir)) {
        printf("<%s@%s:~%s> ", username, hostname, cwd + strlen(home_dir));
    } else {
        printf("<%s@%s:%s> ", username, hostname, cwd);
    }

    fflush(stdout);
}

void handle_input(char *input, char *home_dir) {
    char *commands[100];
    int command_count = 0;
    char *token = strtok(input, ";");

    // Tokenize input based on ';'
    while (token != NULL) {
        commands[command_count++] = token;
        token = strtok(NULL, ";");
    }

    for (int i = 0; i < command_count; i++) {
        // Strip leading/trailing whitespace
        char *command = commands[i];
        while (*command == ' ' || *command == '\t') command++;
        char *end = command + strlen(command) - 1;
        while (end > command && (*end == ' ' || *end == '\t')) end--;
        *(end + 1) = '\0';

        // Check if the command is 'hop'
        if (strncmp(command, "hop", 3) == 0) {
            char *path = command + 3;
            while (*path == ' ' || *path == '\t') path++;  // Skip spaces
            hop(path, home_dir);
        }
        // Check if the command is 'log'
        else if (strncmp(command, "log", 3) == 0) {
            char *subcommand = command + 3;
            while (*subcommand == ' ' || *subcommand == '\t') subcommand++;  // Skip spaces
            if (strcmp(subcommand, "purge") == 0) {
                purge_log();
            } else if (strncmp(subcommand, "execute", 7) == 0) {
                int index = atoi(subcommand + 8);
                log_execute(index);
            } else if (strlen(subcommand) == 0) {
                print_log();
            }
        }
        // Check if the command is 'reveal'
        else if (strncmp(command, "reveal", 6) == 0) {
            char *flags_and_path = command + 6;
            while (*flags_and_path == ' ' || *flags_and_path == '\t') flags_and_path++;  // Skip leading spaces

            char *flags = NULL;
            char *path = NULL;

            // Check if the flags and path are provided
            if (*flags_and_path == '-') {
                flags = flags_and_path;
                path = strchr(flags_and_path, ' ');  // Look for the space separating flags and path
                if (path != NULL) {
                    *path = '\0';  // Terminate flags
                    path++;         // Move to the start of the path
                    while (*path == ' ' || *path == '\t') path++;  // Skip leading spaces in path
                } else {
                    path = home_dir;  // No path provided, default to home_dir
                }
            } else {
                path = flags_and_path;
            }

            if (path == NULL || strlen(path) == 0) {
                path = home_dir;  // Default to home_dir if path is empty or NULL
            }

            if (flags == NULL) {
                flags = "";  // Default to an empty string if no flags are provided
            }

            reveal(flags, path, home_dir);
        }
        // Check if the command is 'proclore'
        else if (strncmp(command, "proclore", 8) == 0) {
            char *pid_str = command + 8;
            while (*pid_str == ' ' || *pid_str == '\t') pid_str++;  // Skip spaces
            int pid = (strlen(pid_str) > 0) ? atoi(pid_str) : 0;
            proclore(pid);
        }
        // Check if the command is 'seek'
        else if (strncmp(command, "seek", 4) == 0) {
            char *flags_and_search = command + 4;
            int only_dirs = 0, only_files = 0, execute_flag = 0;
            char *target = NULL;
            char *directory = NULL;  // Initialize to NULL for later use

            // Parse flags and arguments
            char *token = strtok(flags_and_search, " ");
            while (token != NULL) {
                if (token[0] == '-') {
                    if (strcmp(token, "-d") == 0) {
                        only_dirs = 1;
                    } else if (strcmp(token, "-f") == 0) {
                        only_files = 1;
                    } else if (strcmp(token, "-e") == 0) {
                        execute_flag = 1;
                    }
                } else if (target == NULL) {
                    target = token;
                } else if (directory == NULL) {
                    directory = token;
                }
                token = strtok(NULL, " ");
            }

            // Validate flags
            if (only_dirs && only_files) {
                print_error("Invalid flags!");
                continue;
            }

            // If no target is provided, show usage and continue
            if (target == NULL) {
                print_usage();
                continue;
            }

            // Default to current directory if no directory is provided
            if (directory == NULL) {
                directory = ".";
            }

            // Expand the directory path
            char expanded_directory[PATH_MAX];
            if (realpath(directory, expanded_directory) == NULL) {
                perror("Invalid directory path");
                continue;
            }

            // Call the seek_directory function with parsed arguments
            int found_files = 0, found_dirs = 0;
            char found_path[PATH_MAX] = "";
            seek_directory(target, expanded_directory, only_dirs, only_files, execute_flag, &found_files, &found_dirs, found_path);

            // Handle the -e flag if necessary
            handle_execute_flag(found_files, found_dirs, execute_flag, found_path);
        }
        // If it's not a built-in command, execute it as a system command
        else {
            int background = 0;
            if (command[strlen(command) - 1] == '&') {
                background = 1;
                command[strlen(command) - 1] = '\0';  // Remove '&' from command
            }
            execute_command(command, background);
        }

        // Log the command (if it's not a 'log' command)
        if (strncmp(command, "log", 3) != 0) {
            log_command(command);
        }
    }
}
