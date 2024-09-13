#ifndef SYSTEM_COMMANDS_H
#define SYSTEM_COMMANDS_H

#include <unistd.h>  // Required for pid_t

#define MAX_BG_PROCESSES 100
#define MAX_CMD_LENGTH 1024

// Structure to store background process information
typedef struct {
    pid_t pid;
    char cmd[MAX_CMD_LENGTH];
} BackgroundProcess;

// Hash table to store background processes efficiently
typedef struct {
    BackgroundProcess *processes;
    int size;
    int num_elements;
} BackgroundProcessHashTable;

// Function declarations
BackgroundProcessHashTable *create_hash_table(int size);
void initialize_background_processes();
void insert_background_process(BackgroundProcessHashTable *table, BackgroundProcess *process);
BackgroundProcess *find_background_process(BackgroundProcessHashTable *table, pid_t pid);
void remove_background_process(BackgroundProcessHashTable *table, pid_t pid);
void get_prompt(char *prompt, size_t size , char *home_dir);
void handle_background_process(int sig);
void execute_command(char *cmd, int is_background , char *home);
void initialize_signal_handlers();

extern BackgroundProcessHashTable *bg_processes; // Declaration of the external variable

#endif // SYSTEM_COMMANDS_H
