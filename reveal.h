#include <fcntl.h>
#ifndef REVEAL_H
#define REVEAL_H

#define RESET   "\033[0m"
#define GREEN   "\033[32m"
#define WHITE   "\033[37m"
#define BLUE    "\033[34m"

#include <dirent.h>  // Add this line to properly declare struct dirent

void reveal(const char *flags, const char *path, const char *home_dir);
void print_colored(const char *name, mode_t mode);
void print_long_format(const struct dirent *entry, const char *path);
void resolve_path(const char *path, char *resolved_path, const char *home_dir);
void print_entry(const struct dirent *entry, const char *target_dir, int show_long);

#endif