#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "log.h"
#include "system_commands.h"  // Include for execute_command

char *command_log[MAX_LOG_SIZE];
int log_index = 0;

// Function to log a command
void log_command(const char *cmd) 
{
    if (log_index >= MAX_LOG_SIZE) 
    {
        free(command_log[0]);  // Free the memory of the oldest command
        memmove(command_log, command_log + 1, (MAX_LOG_SIZE - 1) * sizeof(char *));
        log_index--;
    }

    // Duplicate the command string and check for allocation failure
    char *cmd_copy = strdup(cmd);
    if (cmd_copy == NULL) {
        fprintf(stderr, "Error: Memory allocation failed while logging command.\n");
        return;
    }

    command_log[log_index++] = cmd_copy;  // Store the duplicated command
}

// Function to print all logged commands
void print_log() 
{
    for (int i = 0; i < log_index; i++) 
    {
        printf("%d: %s\n", i + 1, command_log[i]);  // Print with 1-based index for user-friendliness
    }
}

// Function to purge all commands from the log
void purge_log() 
{
    for (int i = 0; i < log_index; i++) 
    {
        free(command_log[i]);  // Free each command
    }
    log_index = 0;
}

// Function to execute a command from the log by index
void log_execute(int index , char * home_dir)
{
    if (index < 1 || index > log_index) {
        printf("Invalid log index: %d. Valid range is 1 to %d.\n", index, log_index);
        return;
    }

    char *cmd_to_execute = command_log[index - 1];  // Get the command from the log

    // Execute as a foreground command
    execute_command(cmd_to_execute, 0 ,home_dir);  // Execute in foreground (is_background = 0)
}
