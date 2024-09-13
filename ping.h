#ifndef PING_H
#define PING_H

#include <sys/types.h>

void ping(pid_t pid, int signal_number);
void setup_signal_handlers();
void handle_ctrl_d();

#endif // PING_H