#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <string.h>
#include "ping.h"

extern pid_t get_foreground_pid(void);

void ping(pid_t pid, int signal_number) {
    setup_signal_handlers();
    signal_number %= 32;  // Take modulo with 32
    
    if (kill(pid, 0) == -1) {
        printf("No such process found\n");
        return;
    }

    if (kill(pid, signal_number) == 0) {
        printf("Sent signal %d to process with pid %d\n", signal_number, pid);
    } else {
        perror("Error sending signal");
    }
}

//Ctrl -c
void handle_sigint(int sig) {
    pid_t fg_pid = get_foreground_pid();
    if (fg_pid > 0) {
        kill(fg_pid, SIGINT);
        printf("\nSent SIGINT to process with pid %d\n", fg_pid);
    } else {
        printf("\nNo foreground process to interrupt\n");
    }
}

//Ctrl -z
void handle_sigtstp(int sig) {
    pid_t fg_pid = get_foreground_pid();
    if (fg_pid > 0) {
        kill(fg_pid, SIGTSTP);
        printf("\nSent SIGTSTP to process with pid %d\n", fg_pid);
    } else {
        printf("\nNo foreground process to stop\n");
    }
}

void setup_signal_handlers() {
    struct sigaction sa;
    sa.sa_handler = handle_sigint;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_RESTART;
    if (sigaction(SIGINT, &sa, NULL) == -1) {
        perror("Error setting up SIGINT handler");
    }

    sa.sa_handler = handle_sigtstp;
    if (sigaction(SIGTSTP, &sa, NULL) == -1) {
        perror("Error setting up SIGTSTP handler");
    }
}