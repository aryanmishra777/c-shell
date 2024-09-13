#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <dirent.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include "activities.h"

#define MAX_PROCESSES 1000
#define MAX_COMMAND_LENGTH 256

typedef struct {
    pid_t pid;
    char command[MAX_COMMAND_LENGTH];
    char state[10];
} Process;

Process processes[MAX_PROCESSES];
int process_count = 0;

void add_process(pid_t pid, const char *command, const char *state) {
    if (process_count < MAX_PROCESSES) {
        processes[process_count].pid = pid;
        strncpy(processes[process_count].command, command, MAX_COMMAND_LENGTH - 1);
        processes[process_count].command[MAX_COMMAND_LENGTH - 1] = '\0';
        strncpy(processes[process_count].state, state, 9);
        processes[process_count].state[9] = '\0';
        process_count++;
    }
}

int compare_processes(const void *a, const void *b) {
    return strcmp(((Process *)a)->command, ((Process *)b)->command);
}

void activities() {
    process_count = 0;
    DIR *proc_dir = opendir("/proc");
    if (proc_dir == NULL) {
        perror("Error opening /proc directory");
        return;
    }

    struct dirent *entry;
    while ((entry = readdir(proc_dir)) != NULL) {
        if (entry->d_type == DT_DIR) {
            char *endptr;
            long pid = strtol(entry->d_name, &endptr, 10);
            if (*endptr == '\0') {
                char stat_path[256];
                snprintf(stat_path, sizeof(stat_path), "/proc/%ld/stat", pid);
                
                FILE *stat_file = fopen(stat_path, "r");
                if (stat_file) {
                    char state;
                    char comm[MAX_COMMAND_LENGTH];
                    if (fscanf(stat_file, "%*d (%[^)]) %c", comm, &state) == 2) {
                        const char *state_str = (state == 'R' || state == 'S') ? "Running" : "Stopped";
                        add_process(pid, comm, state_str);
                    }
                    fclose(stat_file);
                }
            }
        }
    }
    closedir(proc_dir);

    qsort(processes, process_count, sizeof(Process), compare_processes);

    for (int i = 0; i < process_count; i++) {
        printf("%d : %s - %s\n", processes[i].pid, processes[i].command, processes[i].state);
    }
}