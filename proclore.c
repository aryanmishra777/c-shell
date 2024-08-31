#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <dirent.h>
#include "proclore.h"

// Function to retrieve and print process information
void proclore(int pid) 
{
    char proc_path[256];
    char exe_path[256];
    char status_path[256];
    char line[256];
    char process_status = '?';  // Default status
    int is_foreground = 0;
    char process_group[32] = "";  // Default empty
    unsigned long virtual_memory = 0;
    ssize_t len;

    // Build the /proc/<pid> path
    snprintf(proc_path, sizeof(proc_path), "/proc/%d", pid);
    
    // Build the /proc/<pid>/status path
    if (snprintf(status_path, sizeof(status_path), "%s/status", proc_path) >= sizeof(status_path)) {
        fprintf(stderr, "Error: status_path buffer overflow.\n");
        return;
    }

    // Build the /proc/<pid>/exe path
    if (snprintf(exe_path, sizeof(exe_path), "%s/exe", proc_path) >= sizeof(exe_path)) {
        fprintf(stderr, "Error: exe_path buffer overflow.\n");
        return;
    }

    // Open the status file to read process information
    FILE *status_file = fopen(status_path, "r");
    if (status_file == NULL) 
    {
        perror("Unable to open status file");
        return;
    }

    // Read through the status file to get the required information
    while (fgets(line, sizeof(line), status_file) != NULL) 
    {
        if (strncmp(line, "State:", 6) == 0) 
        {
            process_status = line[7];  // Process state
            if (strchr(line, '+')) 
            {
                is_foreground = 1; // Check if it is a foreground process
            }
        } 
        else if (strncmp(line, "VmSize:", 7) == 0) 
        {
            sscanf(line, "VmSize: %lu kB", &virtual_memory);  // Virtual memory in kB
        } 
        else if (strncmp(line, "Tgid:", 5) == 0) 
        {
            sscanf(line, "Tgid: %s", process_group);  // Process group ID
        }
    }
    fclose(status_file);

    // Read the executable path
    char link_target[256];  // Temporary buffer for the link target
    len = readlink(exe_path, link_target, sizeof(link_target) - 1);
    if (len != -1) 
    {
        link_target[len] = '\0'; // Null-terminate the target path
        strncpy(exe_path, link_target, sizeof(exe_path) - 1);
        exe_path[sizeof(exe_path) - 1] = '\0'; // Ensure null termination of exe_path
    } 
    else 
    {
        perror("Unable to read executable path");
        return;
    }

    // Print the process information
    printf("pid : %d\n", pid);
    printf("process status : %c%s\n", process_status, is_foreground ? "+" : "");
    printf("Process Group : %s\n", process_group);
    printf("Virtual memory : %lu kB\n", virtual_memory);
    printf("executable path : %s\n", exe_path);
}
