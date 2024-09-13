#ifndef LOG_H
#define LOG_H

#define MAX_LOG_SIZE 15

void log_command(const char *cmd);
void print_log();
void purge_log();
void log_execute(int index , char *home_dir);  // This needs to be declared

#endif