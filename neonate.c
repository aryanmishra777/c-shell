#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <sys/select.h>
#include <dirent.h>     // For DIR, struct dirent, opendir, readdir, closedir
#include <limits.h>     // For PATH_MAX
#include "neonate.h"

pid_t get_newest_pid() {
    pid_t max_pid = 0;
    DIR *proc_dir;
    struct dirent *entry;

    proc_dir = opendir("/proc");
    if (proc_dir == NULL) {
        perror("Failed to open /proc");
        return -1;
    }

    while ((entry = readdir(proc_dir)) != NULL) {
        // Check if the entry is a directory and its name is a number
        if (entry->d_type == DT_DIR) {
            char *endptr;
            long pid = strtol(entry->d_name, &endptr, 10);
            if (*endptr == '\0' && pid > 0 && pid < INT_MAX) {
                if ((pid_t)pid > max_pid) {
                    max_pid = (pid_t)pid;
                }
            }
        }
    }

    closedir(proc_dir);
    return max_pid;
}

void neonate(int time_arg) {
    fd_set rfds;
    struct timeval tv;
    int retval;

    // Set stdin to non-blocking mode
    int flags = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, flags | O_NONBLOCK);

    while (1) {
        pid_t newest_pid = get_newest_pid();
        if (newest_pid > 0) {
            printf("%d\n", newest_pid);
        }

        FD_ZERO(&rfds);
        FD_SET(STDIN_FILENO, &rfds);

        tv.tv_sec = time_arg;
        tv.tv_usec = 0;

        retval = select(STDIN_FILENO + 1, &rfds, NULL, NULL, &tv);

        if (retval == -1) {
            perror("select()");
            break;
        } else if (retval) {
            char c;
            if (read(STDIN_FILENO, &c, 1) > 0 && c == 'x') {
                break;
            }
        }
    }

    // Reset stdin to blocking mode
    fcntl(STDIN_FILENO, F_SETFL, flags);
}