#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <sys/wait.h>
#include "fg_bg.h"
#include "system_commands.h"

extern BackgroundProcessHashTable *bg_processes;

void fg(pid_t pid) {
    BackgroundProcess *process = find_background_process(bg_processes, pid);
    if (process == NULL) {
        printf("No such process found\n");
        return;
    }

    // Remove the process from the background processes list
    remove_background_process(bg_processes, pid);

    // Give the process control of the terminal
    tcsetpgrp(STDIN_FILENO, pid);

    // Send SIGCONT in case the process was stopped
    kill(-pid, SIGCONT);

    int status;
    waitpid(pid, &status, WUNTRACED);

    // Return control to the shell
    tcsetpgrp(STDIN_FILENO, getpgrp());

    if (WIFSTOPPED(status)) {
        printf("Process %d stopped\n", pid);
        // Re-add the process to the background processes list if it was stopped
        insert_background_process(bg_processes, process);
    }
}

void bg(pid_t pid) {
    BackgroundProcess *process = find_background_process(bg_processes, pid);
    if (process == NULL) {
        printf("No such process found\n");
        return;
    }

    // Send SIGCONT to the process
    if (kill(pid, SIGCONT) < 0) {
        perror("Failed to send SIGCONT");
        return;
    }

    printf("[%d] %s &\n", pid, process->cmd);
}