#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <linux/limits.h>
#include <unistd.h>
#include <errno.h>

void print_usage() {
    printf("Usage: seek [-d|-f] [-e] <target> [directory]\n");
}

void print_error(const char *message) {
    fprintf(stderr, "%s\n", message);
}

void print_result(const char *path, int is_dir) {
    if (is_dir) {
        printf("\033[34m%s/\033[0m\n", path); // Blue for directories
    } else {
        printf("\033[32m%s\033[0m\n", path); // Green for files
    }
}

int starts_with(const char *str, const char *prefix) {
    return strncmp(str, prefix, strlen(prefix)) == 0;
}

// Recursive function to seek within a directory
void seek_directory(const char *target, const char *base_path, int only_dirs, int only_files, int execute_flag, int *found_files, int *found_dirs, char *found_path) {
    DIR *dir;
    struct dirent *entry;
    struct stat statbuf;
    char path[PATH_MAX];

    if ((dir = opendir(base_path)) == NULL) {
        return;
    }

    while ((entry = readdir(dir)) != NULL) {
        snprintf(path, sizeof(path), "%s/%s", base_path, entry->d_name);

        // Skip "." and ".."
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue;
        }

        // Get file status
        if (stat(path, &statbuf) == -1) {
            continue; // Ignore entries that we can't stat
        }

        // If it's a directory, recursively search it
        if (S_ISDIR(statbuf.st_mode)) {
            if (starts_with(entry->d_name, target) && !only_files) {
                print_result(path + strlen(base_path) + 1, 1); // Print relative path
                (*found_dirs)++;
                strncpy(found_path, path, PATH_MAX);
            }
            seek_directory(target, path, only_dirs, only_files, execute_flag, found_files, found_dirs, found_path);
        } else {
            // Check if the current entry matches the target file
            if (starts_with(entry->d_name, target) && !only_dirs) {
                print_result(path + strlen(base_path) + 1, 0); // Print relative path
                (*found_files)++;
                strncpy(found_path, path, PATH_MAX);
            }
        }
    }
    closedir(dir);
}

void handle_execute_flag(int found_files, int found_dirs, int execute_flag, char *found_path) {
    if (execute_flag) {
        if (found_files == 1 && found_dirs == 0) {
            FILE *file = fopen(found_path, "r");
            if (file) {
                char ch;
                while ((ch = fgetc(file)) != EOF) {
                    putchar(ch);
                }
                fclose(file);
            } else {
                print_error("Missing permissions for task!");
            }
        } else if (found_dirs == 1 && found_files == 0) {
            if (chdir(found_path) == -1) {
                print_error("Missing permissions for task!");
            }
        } else if (found_files + found_dirs > 1) {
            print_error("Ambiguous match. Multiple targets found.");
        }
    }
}