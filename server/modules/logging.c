#include "logging.h"
#include <stdio.h>
#include <stdarg.h>

static FILE* logFile = NULL;

void log_event(const char* fmt, ...) {
    if (!logFile) {
        logFile = fopen("server.log", "a");
        if (!logFile) return;
    }
    va_list args;
    va_start(args, fmt);
    vfprintf(logFile, fmt, args);
    fprintf(logFile, "\n");
    fflush(logFile);
    va_end(args);
}

void close_log() {
    if (logFile) {
        fclose(logFile);
        logFile = NULL;
    }
} 