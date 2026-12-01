#pragma once

#include <sys/types.h>

#include <string>

// Defines common data structures used across the monitor application.

// WATCHING is appended last so the existing values keep their numbers. It means the
// monitor has detached from init after a successful injection and is waiting on a pidfd
// for the zygote to exit, at which point it re-seizes init. Injection is healthy in this
// state, so for status purposes it counts as active, like TRACING; for ptrace purposes
// init is not seized, like STOPPED.
enum TracingState { TRACING = 1, STOPPING, STOPPED, EXITING, WATCHING };

struct Status {
    bool supported = false;
    bool zygote_injected = false;
    bool daemon_running = false;
    pid_t daemon_pid = -1;
    std::string daemon_info;
    std::string daemon_error_info;
};

struct StartCounter {
    struct timespec last_start_time{.tv_sec = 0, .tv_nsec = 0};
    int count = 0;
};
