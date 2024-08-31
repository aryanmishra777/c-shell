#ifndef SHELL_H
#define SHELL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <pwd.h>
#include <limits.h>
#include <errno.h>

// Function prototypes
void display_prompt(char *home_dir);
void handle_input(char *input, char *home_dir);

#endif
