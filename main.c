#include "shell.h"

int main() {
    char home_dir[PATH_MAX];
    char input[1024];

    // Get the current working directory as the home directory
    if (getcwd(home_dir, sizeof(home_dir)) == NULL) {
        perror("getcwd() error");
        return 1;
    }

    while (1) {
        // Display the prompt
        display_prompt(home_dir);

        // Get user input
        if (fgets(input, sizeof(input), stdin) == NULL) {
            perror("fgets() error");
            continue;
        }

        // Remove newline character from the input
        input[strcspn(input, "\n")] = '\0';

        // Handle the input (tokenizing and executing commands)
        handle_input(input, home_dir);
    }

    return 0;
}
