#ifndef SEEK_H
#define SEEK_H

void print_usage();
void print_error(const char *message);
void print_result(const char *path, int is_dir);
void seek_directory(const char *target, const char *base_path, int only_dirs, int only_files, int execute_flag, int *found_files, int *found_dirs, char *found_path);
void handle_execute_flag(int found_files, int found_dirs, int execute_flag, char *found_path);

#endif