#include "shell.h"
#include <linux/limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to run commands from the .myshrc file
void run_myshrc(char *home_dir) {
    FILE *file = fopen(".myshrc", "r");
    if (file == NULL) {
        perror("Unable to open .myshrc");
        return;
    }

    char line[1024];
    while (fgets(line, sizeof(line), file) != NULL) {
        // Remove the newline character
        line[strcspn(line, "\n")] = '\0';

        // Skip empty lines or lines that start with comments
        if (line[0] == '\0' || line[0] == '#') {
            continue;
        }

        // Check if line is an alias definition
        char *equals = strchr(line, '=');
        if (equals != NULL) {
            *equals = '\0';  // Split at '='
            char *name = line;
            char *command = equals + 1;

            // Add the alias
            add_alias(name, command);
        } 
    }

    fclose(file);
}

int main() {
    char home_dir[PATH_MAX];
    char input[1024];

    // Get the current working directory as the home directory
    if (getcwd(home_dir, sizeof(home_dir)) == NULL) {
        perror("getcwd() error");
        return 1;
    }

    // Run the .myshrc file before starting the shell
    run_myshrc(home_dir);

    extern int exit_flag;


    while (exit_flag != 0) {
        // Display the prompt
        display_prompt(home_dir);

        // Get user input
         if (fgets(input, sizeof(input), stdin) == NULL) {
            // Handle Ctrl-D (EOF)
            printf("\nLogging out of shell...\n");
            break;  // Exit the loop, which will end the program
        }

        // Remove newline character from the input
        input[strcspn(input, "\n")] = '\0';

        // Handle the input (tokenizing and executing commands)
        handle_input(input, home_dir);
    }

    return 0;
}
