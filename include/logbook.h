#ifndef LOGBOOK_H
#define LOGBOOK_H

#include <stdio.h>

enum LogLevel {
	LOG_DEBUG = 1 << 0,
	LOG_INFO = 1 << 1,
	LOG_WARN = 1 << 2,
	LOG_ERROR = 1 << 3
};

typedef struct LogSubsystem LogSubsystem;

void log_create(const char *log_file_name, int enabled_log_level);
void log_event(const char* subsystem, enum LogLevel level, const char *fmt, ...);
void set_enabled_logs(int enabled_log_levels);
void log_destroy(void);

#endif