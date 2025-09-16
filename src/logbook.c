
#include "logbook.h"
#include <stdarg.h>

#define LOG_BIT_MASK 0xFF

struct {
	const char* name;
} LogSubsytem;

typedef struct {
	FILE *out;
	int enabled_log_levels;
} Logbook_t;

// ==========================================

// singleton
static Logbook_t logbook;

void log_create(const char *log_file_name, int enabled_log_levels) {
	FILE *fp = fopen(log_file_name, "w");
	if (!fp) {
		fprintf(stderr, "Failed to create logbook: %s \n", log_file_name);
	}
	
	logbook = (Logbook_t){};
	logbook.out = fp;
	logbook.enabled_log_levels = enabled_log_levels;
}

void set_enabled_logs(int enabled_log_levels) {
	logbook.enabled_log_levels = enabled_log_levels;
}

void log_event(const char* subsystem, enum LogLevel level, const char *fmt, ...) {

	if (!(level & logbook.enabled_log_levels)) return;

	va_list args;
	va_start(args, fmt);
	fprintf(logbook.out, "[%s] ", subsystem);
	vfprintf (logbook.out, fmt, args);
	fprintf(logbook.out, "\n");
	va_end(args);
}

void log_destroy(void) {
	fclose(logbook.out);
}