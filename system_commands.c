#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>
#include <time.h>
#include "system_commands.h"

// Handler for completed background processes
void handle_background_process(int sig) {
    int status;
    pid_t pid;

    // Wait for any child process
    while ((pid = waitpid(-1, &status, WNOHANG)) > 0) {
        if (WIFEXITED(status)) {
            printf("\nProcess %d exited normally with status %d\n", pid, WEXITSTATUS(status));
        } else if (WIFSIGNALED(status)) {
            printf("\nProcess %d exited abnormally with signal %d\n", pid, WTERMSIG(status));
        }
        fflush(stdout);  // Ensure output is not buffered
    }
}

// Function to initialize signal handlers
void initialize_signal_handlers() {
    struct sigaction sa;
    sa.sa_handler = handle_background_process;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_RESTART | SA_NOCLDSTOP;  // Restart interrupted syscalls, don't handle stopped children
    if (sigaction(SIGCHLD, &sa, NULL) == -1) {
        perror("Error setting up SIGCHLD handler");
        exit(EXIT_FAILURE);
    }
}

// Function to execute a system command
void execute_command(char *cmd, int is_background) {
    pid_t pid = fork();  // Fork the process

    if (pid < 0) {
        perror("Fork failed");  // Handle fork failure
        return;
    }

    if (pid == 0) {  // Child process
        char *args[] = {"/bin/bash", "-c", (char *)cmd, NULL};  // Use bash to execute the command
        
        if (is_background) {
            setpgid(0, 0);  // Create a new process group for the background process
        }
        
        execvp(args[0], args);  // Execute command
        perror("Execution failed");  // Only reached if execvp fails
        exit(EXIT_FAILURE);
    } else {  // Parent process
        if (is_background) {
            printf("[Process running in background: %d]\n", pid);  // Inform user of background process PID
        } else {
            int status;
            clock_t start_time = clock();  // Record start time
            waitpid(pid, &status, 0);  // Wait for the child process
            clock_t end_time = clock();  // Record end time
            double elapsed_time = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;

            // Print elapsed time if it exceeds 2 seconds
            if (elapsed_time > 2.0) {
                printf("<%s : %ds>\n", cmd, (int)elapsed_time);
            }
        }
    }
}

// Optional: Function to handle errors gracefully
void handle_execution_error(const char *cmd) {
    perror(cmd);  // Print the error related to the command
    exit(EXIT_FAILURE);
}
