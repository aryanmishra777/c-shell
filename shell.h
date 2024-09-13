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

#define MAX_ALIASES 100
#define MAX_PIPES 10
#define MAX_PROMPT_LENGTH 256

typedef struct {
    char name[50];
    char command[256];
} Alias;

// Extern declarations for global variables
extern Alias aliases[MAX_ALIASES];
extern int alias_count;

// Function prototypes
void add_alias(const char *name, const char *command);
char *get_alias_command(const char *name);
void display_prompt(char *home_dir);
void handle_input(char *input, char *home_dir);

#endif
