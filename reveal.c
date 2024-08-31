#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <dirent.h>
#include <sys/stat.h>
#include <pwd.h>
#include <grp.h>
#include <time.h>
#include <sys/types.h>
#include <linux/limits.h>  // For PATH_MAX
#include <errno.h>   // For error handling
#include <fcntl.h>
#include "reveal.h"

// Function to handle color-coded output based on file type
void print_colored(const char *name, mode_t mode) 
{
    if (S_ISDIR(mode)) 
    {
        printf(BLUE "%s" RESET, name); // Blue for directories
    } 
    else if (mode & S_IXUSR) 
    {
        printf(GREEN "%s" RESET, name); // Green for executables
    } 
    else 
    {
        printf(WHITE "%s" RESET, name); // White for regular files
    }
}

// Function to print detailed information like the 'ls -l' command
void print_long_format(const struct dirent *entry, const char *path) 
{
    struct stat file_stat;
    char full_path[PATH_MAX];

    // Ensure the full path length does not exceed buffer size
    if (snprintf(full_path, sizeof(full_path), "%s/%s", path, entry->d_name) >= sizeof(full_path)) 
    {
        fprintf(stderr, "Path length exceeds buffer size: %s/%s\n", path, entry->d_name);
        return;
    }

    if (stat(full_path, &file_stat) == -1) 
    {
        perror("stat failed");
        return;
    }

    // File type and permissions
    printf("%c", S_ISDIR(file_stat.st_mode) ? 'd' : '-');
    printf("%c", (file_stat.st_mode & S_IRUSR) ? 'r' : '-');
    printf("%c", (file_stat.st_mode & S_IWUSR) ? 'w' : '-');
    printf("%c", (file_stat.st_mode & S_IXUSR) ? 'x' : '-');
    printf("%c", (file_stat.st_mode & S_IRGRP) ? 'r' : '-');
    printf("%c", (file_stat.st_mode & S_IWGRP) ? 'w' : '-');
    printf("%c", (file_stat.st_mode & S_IXGRP) ? 'x' : '-');
    printf("%c", (file_stat.st_mode & S_IROTH) ? 'r' : '-');
    printf("%c", (file_stat.st_mode & S_IWOTH) ? 'w' : '-');
    printf("%c ", (file_stat.st_mode & S_IXOTH) ? 'x' : '-');

    // Number of hard links
    printf("%ld ", file_stat.st_nlink);

    // Owner and group name
    struct passwd *pw = getpwuid(file_stat.st_uid);
    struct group  *gr = getgrgid(file_stat.st_gid);
    printf("%s ", pw ? pw->pw_name : "UNKNOWN");
    printf("%s ", gr ? gr->gr_name : "UNKNOWN");

    // File size
    printf("%5ld ", file_stat.st_size);

    // Last modified time
    char time_buf[80];
    strftime(time_buf, sizeof(time_buf), "%b %d %H:%M", localtime(&file_stat.st_mtime));
    printf("%s ", time_buf);

    // File name with color coding
    print_colored(entry->d_name, file_stat.st_mode);
    printf("\n");
}

// Function to handle special symbols and resolve paths
void resolve_path(const char *path, char *resolved_path, const char *home_dir) 
{
    if (path == NULL || strlen(path) == 0) 
    {
        // No path provided, set to current directory
        if (!getcwd(resolved_path, PATH_MAX)) 
        {
            perror("getcwd failed");
            exit(EXIT_FAILURE);
        }
    }
    else if (strcmp(path, "~") == 0) 
    {
        strncpy(resolved_path, home_dir, PATH_MAX - 1);
        resolved_path[PATH_MAX - 1] = '\0';
    } 
    else 
    {
        if (realpath(path, resolved_path) == NULL) 
        {
            fprintf(stderr, "Error resolving path '%s': %s\n", path, strerror(errno));
            exit(EXIT_FAILURE);
        }
    }
}

// Unified function to handle directory entry printing
void print_entry(const struct dirent *entry, const char *target_dir, int show_long) 
{
    struct stat file_stat;
    char full_path[PATH_MAX];

    if (snprintf(full_path, sizeof(full_path), "%s/%s", target_dir, entry->d_name) >= sizeof(full_path)) 
    {
        fprintf(stderr, "Path length exceeds buffer size: %s/%s\n", target_dir, entry->d_name);
        return;
    }

    if (stat(full_path, &file_stat) == -1) 
    {
        perror("stat failed");
        return;
    }

    if (show_long) 
    {
        print_long_format(entry, target_dir);
    } 
    else 
    {
        print_colored(entry->d_name, file_stat.st_mode);
        printf("\n");
    }
}

// Function to handle the 'reveal' command with various flags
void reveal(const char *flags, const char *path, const char *home_dir) 
{
    int show_all = 0, show_long = 0;
    char target_dir[PATH_MAX];
    struct dirent **namelist;
    int n;

    // Process flags, handle multiple occurrences and combinations
    for (int i = 0; flags[i] != '\0'; i++) 
    {
        if (flags[i] == 'a') show_all = 1;
        if (flags[i] == 'l') show_long = 1;
    }

    // Resolve the target directory path
    resolve_path(path, target_dir, home_dir);

    // Scan the directory and sort the entries lexicographically
    n = scandir(target_dir, &namelist, NULL, alphasort);
    if (n < 0) 
    {
        perror("scandir failed");
        exit(EXIT_FAILURE);
    } 

    // Print the directory contents based on flags
    for (int i = 0; i < n; i++) 
    {
        // Skip hidden files if 'show_all' is not set
        if (!show_all && namelist[i]->d_name[0] == '.') 
        {
            free(namelist[i]);
            continue;
        }

        print_entry(namelist[i], target_dir, show_long);
        free(namelist[i]);
    }
    free(namelist);
}
