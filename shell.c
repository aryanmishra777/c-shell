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
#include <linux/limits.h>
#include <bits/local_lim.h>
#include "ping.h"
#include "activities.h"
#include "fg_bg.h"
#include "neonate.h"
#include "iman.h"
#include <ctype.h>

int exit_flag = 1;
extern int get_prompt_flag;

// Define global variables
Alias aliases[MAX_ALIASES];
int alias_count = 0;

pid_t foreground_pid = 0;

pid_t get_foreground_pid() {
    return foreground_pid;
}

void add_alias(const char *name, const char *command) {
    if (alias_count >= MAX_ALIASES) {
        printf("Alias limit reached!\n");
        return;
    }
    strcpy(aliases[alias_count].name, name);
    strcpy(aliases[alias_count].command, command);
    alias_count++;
}

char *get_alias_command(const char *name) {
    for (int i = 0; i < alias_count; i++) {
        if (strcmp(aliases[i].name, name) == 0) {
            return aliases[i].command;
        }
    }
    return NULL;  // Not found
}

void display_prompt(char *home_dir) {

    // If get_prompt_flag is set, use the system_commands.c prompt
    if (get_prompt_flag) {
        get_prompt_flag = 0;  // Reset the flag
    } else {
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
    }

    fflush(stdout);
}

void execute_piped_command(char *command, int input_fd, int output_fd) {
    char *args[64];
    int arg_count = 0;
    char *token = strtok(command, " \t");
    
    while (token != NULL) {
        args[arg_count++] = token;
        token = strtok(NULL, " \t");
    }
    args[arg_count] = NULL;

    if (input_fd != STDIN_FILENO) {
        dup2(input_fd, STDIN_FILENO);
        close(input_fd);
    }

    if (output_fd != STDOUT_FILENO) {
        dup2(output_fd, STDOUT_FILENO);
        close(output_fd);
    }

    execvp(args[0], args);
    perror("execvp");
    exit(1);
}

void handle_pipes_and_redirection(char *command) {
    int pipe_count = 0;
    char *commands[MAX_PIPES + 1];
    int pipe_fds[MAX_PIPES][2];
    char *input_file = NULL;
    char *output_file = NULL;
    int append_mode = 0;

    // Split the command by pipes and count them
    commands[0] = strtok(command, "|");
    while ((commands[++pipe_count] = strtok(NULL, "|")) != NULL && pipe_count < MAX_PIPES);

    if (pipe_count > MAX_PIPES) {
        fprintf(stderr, "Too many pipes\n");
        return;
    }

    // Check for invalid use of pipes
    if (strlen(commands[0]) == 0 || strlen(commands[pipe_count - 1]) == 0) {
        fprintf(stderr, "Invalid use of pipe\n");
        return;
    }

    // Check for input/output redirection in the first and last command
    char *input_redirect = strchr(commands[0], '<');
    char *output_redirect = strrchr(commands[pipe_count - 1], '>');

    if (input_redirect) {
        *input_redirect = '\0';
        input_file = strtok(input_redirect + 1, " \t");
    }

    if (output_redirect) {
        if (*(output_redirect - 1) == '>') {
            append_mode = 1;
            *(output_redirect - 1) = '\0';
        } else {
            *output_redirect = '\0';
        }
        output_file = strtok(output_redirect + 1, " \t");
    }

    // Create pipes
    for (int i = 0; i < pipe_count - 1; i++) {
        if (pipe(pipe_fds[i]) == -1) {
            perror("pipe");
            return;
        }
    }

    // Execute commands
    for (int i = 0; i < pipe_count; i++) {
        pid_t pid = fork();

        if (pid == 0) {
            // Child process
            int input_fd = STDIN_FILENO;
            int output_fd = STDOUT_FILENO;

            // Set up input redirection for the first command
            if (i == 0 && input_file) {
                input_fd = open(input_file, O_RDONLY);
                if (input_fd == -1) {
                    perror("No such input file found!");
                    exit(1);
                }
            }
            // Set up pipe input for non-first commands
            else if (i > 0) {
                input_fd = pipe_fds[i - 1][0];
            }

            // Set up output redirection for the last command
            if (i == pipe_count - 1 && output_file) {
                int flags = O_WRONLY | O_CREAT;
                if (append_mode) {
                    flags |= O_APPEND;
                } else {
                    flags |= O_TRUNC;
                }
                output_fd = open(output_file, flags, 0644);
                if (output_fd == -1) {
                    perror("Error opening output file");
                    exit(1);
                }
            }
            // Set up pipe output for non-last commands
            else if (i < pipe_count - 1) {
                output_fd = pipe_fds[i][1];
            }

            execute_piped_command(commands[i], input_fd, output_fd);
        } else if (pid < 0) {
            perror("fork");
            return;
        }

        // Close unused pipe ends in the parent
        if (i > 0) {
            close(pipe_fds[i - 1][0]);
        }
        if (i < pipe_count - 1) {
            close(pipe_fds[i][1]);
        }
    }

    // Wait for all child processes to finish
    for (int i = 0; i < pipe_count; i++) {
        wait(NULL);
    }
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

        // Check if the command matches an alias
        char *alias_command = get_alias_command(command);
        if (alias_command != NULL) {
            strcpy(command, alias_command);  // Substitute alias
        }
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
                log_execute(index , home_dir);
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
            char *directory = NULL;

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

            // Handle the "No match found!" case
            if (found_files == 0 && found_dirs == 0) {
                printf("No match found!\n");
            } else {
                // Handle the -e flag if necessary
                handle_execute_flag(found_files, found_dirs, execute_flag, found_path);
            }
        }
        // For exiting
        else if(strncmp(command, "exit", 4) == 0)
        {
            exit_flag = 0;
        }
        // If it's not a built-in command, check for I/O redirection and piping
         else if (strchr(command, '|') != NULL || strchr(command, '<') != NULL || strchr(command, '>') != NULL) 
         {
            handle_pipes_and_redirection(command);
        }
        
        else if (strcmp(command, "activities") == 0) {
            activities();
        }

        // Check for "ping" command
        else if (strncmp(command, "ping", 4) == 0) {
            char *args[3];
            int arg_count = 0;
            char *token = strtok(command, " \t");
        
            while (token != NULL && arg_count < 3) {
                args[arg_count++] = token;
                token = strtok(NULL, " \t");
            }

            if (arg_count != 3) {
                printf("Usage: ping <pid> <signal_number>\n");
            } else {
                pid_t pid = atoi(args[1]);
                int signal_number = atoi(args[2]);
                ping(pid, signal_number);
            }
        }

        else if (strncmp(command, "fg", 2) == 0) {
            pid_t pid = atoi(command + 3);
            fg(pid);
        }
 
        else if (strncmp(command, "bg", 2) == 0) {
            pid_t pid = atoi(command + 3);
            bg(pid);
        }
 
        else if (strncmp(command, "neonate", 7) == 0) {
            char *time_arg_str = command + 11;  // Skip "neonate -n "
            int time_arg = atoi(time_arg_str);
            if (time_arg > 0) {
                neonate(time_arg);
            } else {
                printf("Invalid time argument for neonate\n");
            }
        }

        else if (strncmp(command, "iMan", 4) == 0) {
            char *man_command = command + 4;
            while(isspace((unsigned char)*man_command)) man_command++;  // Trim leading spaces
            if (*man_command == '\0') {
                printf("Usage: iMan <command>\n");
            } else {
                iman(man_command);
            }
        }
        // If it's not a built-in command or I/O redirection or piping, execute it as a system command
        else {
            int background = 0;
            if (command[strlen(command) - 1] == '&') {
                background = 1;
                command[strlen(command) - 1] = '\0';  // Remove '&' from command
            }
            execute_command(command, background , home_dir);
        }

        // Log the command (if it's not a 'log' command)
        if (strncmp(command, "log", 3) != 0) {
            log_command(command);
        }
    }
}