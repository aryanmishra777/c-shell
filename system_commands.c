#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>
#include <time.h>
#include <linux/limits.h>
#include <pwd.h>
#include <sys/utsname.h>
#include "system_commands.h"

#define MAX_PROMPT_LENGTH 256
int get_prompt_flag = 0;

BackgroundProcessHashTable *bg_processes = NULL;

// Function to create a hash table
BackgroundProcessHashTable *create_hash_table(int size) {
    BackgroundProcessHashTable *table = (BackgroundProcessHashTable *)malloc(sizeof(BackgroundProcessHashTable));
    if (!table) {
        perror("Failed to allocate memory for hash table");
        exit(EXIT_FAILURE);
    }
    table->size = size;
    table->num_elements = 0;
    table->processes = (BackgroundProcess *)calloc(size, sizeof(BackgroundProcess));
    if (!table->processes) {
        perror("Failed to allocate memory for processes");
        free(table);
        exit(EXIT_FAILURE);
    }
    return table;
}

// Function to initialize the hash table
void initialize_background_processes() {
    bg_processes = create_hash_table(MAX_BG_PROCESSES);  // Initialize the hash table
}

// Function to hash a PID
int hash_function(pid_t pid) {
    return pid % MAX_BG_PROCESSES;
}

// Function to insert a background process into the hash table
void insert_background_process(BackgroundProcessHashTable *table, BackgroundProcess *process) {
    if (!table || !process) return; // Check for NULL pointers

    int index = hash_function(process->pid);
    int original_index = index;
    while (table->processes[index].pid != 0) {
        index = (index + 1) % table->size;
        if (index == original_index) {
            printf("Hash table is full, cannot insert process.\n");
            return;
        }
    }
    table->processes[index] = *process;
    table->num_elements++;
}

// Function to find a background process in the hash table
BackgroundProcess *find_background_process(BackgroundProcessHashTable *table, pid_t pid) {
    if (!table) return NULL; // Check for NULL pointer

    int index = hash_function(pid);
    int original_index = index;
    while (table->processes[index].pid != 0 && table->processes[index].pid != pid) {
        index = (index + 1) % table->size;
        if (index == original_index) {
            return NULL; // Process not found
        }
    }
    if (table->processes[index].pid == pid) {
        return &table->processes[index];
    }
    return NULL;
}

// Function to remove a background process from the hash table
void remove_background_process(BackgroundProcessHashTable *table, pid_t pid) {
    if (!table) return; // Check for NULL pointer

    int index = hash_function(pid);
    int original_index = index;
    while (table->processes[index].pid != 0 && table->processes[index].pid != pid) {
        index = (index + 1) % table->size;
        if (index == original_index) {
            return; // Process not found
        }
    }
    if (table->processes[index].pid == pid) {
        table->processes[index].pid = 0;
        table->num_elements--;
    }
}

void get_prompt(char *prompt, size_t size, char *home_dir) {
    struct passwd *pw = getpwuid(getuid());
    struct utsname uname_data;
    char cwd[PATH_MAX];

    uname(&uname_data);
    getcwd(cwd, sizeof(cwd));

    // If the current directory is within the home directory, use '~' for home
    if (strstr(cwd, home_dir) == cwd) {
        snprintf(prompt, size, "<%s@%s:~%s>", pw->pw_name, uname_data.nodename, cwd + strlen(home_dir));
    } else {
        snprintf(prompt, size, "<%s@%s:%s>", pw->pw_name, uname_data.nodename, cwd);
    }
}

void handle_background_process(int sig) {
    int status;
    pid_t pid;

    // Loop to handle multiple terminating child processes
    while ((pid = waitpid(-1, &status, WNOHANG)) > 0) {
        BackgroundProcess *process = find_background_process(bg_processes, pid);
        if (process) {
            if (WIFEXITED(status)) {
                int exit_status = WEXITSTATUS(status);
                if (exit_status == 127) {
                    printf("\n%s failed: Command not found (%d)\n", process->cmd, pid);
                } else {
                    printf("\n%s exited normally (%d) with exit status %d\n", process->cmd, pid, exit_status);
                }
            } else if (WIFSIGNALED(status)) {
                printf("\n%s exited abnormally (%d) with signal %d\n", process->cmd, pid, WTERMSIG(status));
            }
            remove_background_process(bg_processes, pid);
            fflush(stdout);
        }
    }
}


// Function to initialize signal handlers
void initialize_signal_handlers() {
    struct sigaction sa;
    sa.sa_handler = handle_background_process;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_RESTART | SA_NOCLDSTOP;
    if (sigaction(SIGCHLD, &sa, NULL) == -1) {
        perror("Error setting up SIGCHLD handler");
        exit(EXIT_FAILURE);
    }
}

// Function to execute a system command
void execute_command(char *cmd, int is_background , char *home) {
    pid_t pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        return;
    }

    if (pid == 0) {  // Child process
        char *args[] = {"/bin/bash", "-c", cmd, NULL};

        if (is_background) {
            setpgid(0, 0);
        }

        execvp(args[0], args);
        perror("Execution failed");
        exit(EXIT_FAILURE);
    } else {  // Parent process
        if (is_background) {
            initialize_background_processes();
            initialize_signal_handlers();
            printf("[%d] %s\n", pid, cmd);  // Print PID and command for background process
            if (bg_processes->num_elements < MAX_BG_PROCESSES) {
                BackgroundProcess process;
                process.pid = pid;
                strncpy(process.cmd, cmd, MAX_CMD_LENGTH - 1);
                process.cmd[MAX_CMD_LENGTH - 1] = '\0';
                insert_background_process(bg_processes, &process);
            } else {
                printf("Warning: Maximum number of background processes reached.\n");
            }
        } else {
            int status;
            struct timespec start, end;
            clock_gettime(CLOCK_MONOTONIC, &start);  // Start wall-clock time

            waitpid(pid, &status, 0);
            clock_gettime(CLOCK_MONOTONIC, &end);    // End wall-clock time

            double elapsed_time = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;

            if (elapsed_time > 2.0) {
                char prompt[MAX_PROMPT_LENGTH];
                get_prompt_flag = 1;
                get_prompt(prompt, sizeof(prompt) , home);
                printf("%s %s : %ds> ", prompt, cmd, (int)elapsed_time);
            }
        }
    }
}