#ifndef SYSTEM_COMMANDS_H
#define SYSTEM_COMMANDS_H

void handle_background_process(int sig);
void execute_command(char *cmd, int is_background);
void handle_execution_error(const char *cmd);
void initialize_signal_handlers();

#endif