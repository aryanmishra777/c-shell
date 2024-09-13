#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <limits.h>

char last_dir[4096] = "";  // Holds the last directory for 'hop -'

// Function to strip single quotes from arguments
void strip_single_quotes(char *str) {
    char *start = str;
    char *end = str + strlen(str) - 1;
    if (*start == '\'' && *end == '\'') {
        *end = '\0';  
        memmove(str, str + 1, strlen(str));  
    }
}

// Main 'hop' function
void hop(const char *path_list, const char *home_dir) {
    char current_dir[4096];

    // If no path is provided, hop to the home directory
    if (path_list == NULL || strlen(path_list) == 0) {
        if (chdir(home_dir) == -1) {
            perror("hop failed");
        } else {
            getcwd(current_dir, sizeof(current_dir));
            printf("%s\n", current_dir);
        }
        return;
    }

    char *input_copy = strdup(path_list);
    char *token = strtok(input_copy, " ");
    
    while (token != NULL) {
        char *target_dir = NULL;
        size_t target_dir_len = 0;

        // Handle arguments with quotes
        if (token[0] == '\'') {
            char quoted_arg[4096] = "";
            strcat(quoted_arg, token);
            while (token[strlen(token) - 1] != '\'' && (token = strtok(NULL, " ")) != NULL) {
                strcat(quoted_arg, " ");
                strcat(quoted_arg, token);
            }
            strip_single_quotes(quoted_arg);
            token = quoted_arg;
        }

        // Determine the target directory based on the token
        if (strcmp(token, "~") == 0) {
            target_dir_len = strlen(home_dir) + 1;
            target_dir = malloc(target_dir_len);
            strcpy(target_dir, home_dir);
        } else if (strcmp(token, "-") == 0) {
            if (strlen(last_dir) == 0) {
                printf("No previous directory.\n");
                token = strtok(NULL, " ");
                continue;
            }
            target_dir_len = strlen(last_dir) + 1;
            target_dir = malloc(target_dir_len);
            strcpy(target_dir, last_dir);
        } else if (strcmp(token, ".") == 0) {
            getcwd(current_dir, sizeof(current_dir));
            target_dir_len = strlen(current_dir) + 1;
            target_dir = malloc(target_dir_len);
            strcpy(target_dir, current_dir);
        } else if (strcmp(token, "..") == 0) {
            target_dir_len = 3; // ".." + '\0'
            target_dir = malloc(target_dir_len);
            strcpy(target_dir, "..");
        } else if (token[0] == '/') {
            // Handle absolute paths
            target_dir_len = strlen(token) + 1;
            target_dir = malloc(target_dir_len);
            strcpy(target_dir, token);
        } else {
            getcwd(current_dir, sizeof(current_dir));
            target_dir_len = strlen(current_dir) + strlen(token) + 2; // '/' + '\0'
            target_dir = malloc(target_dir_len);
            snprintf(target_dir, target_dir_len, "%s/%s", current_dir, token);
        }

        // Get the current directory before changing
        getcwd(current_dir, sizeof(current_dir));

        // Attempt to change the directory
        if (chdir(target_dir) == -1) {
            perror("hop failed");
        } else {
            strcpy(last_dir, current_dir);  // Update the last directory
            getcwd(current_dir, sizeof(current_dir));
            printf("%s\n", current_dir);
        }

        free(target_dir); // Free dynamically allocated memory
        token = strtok(NULL, " ");
    }

    free(input_copy);
}
