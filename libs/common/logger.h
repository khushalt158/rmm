/*
 * logger.h — thin convenience wrapper around rxi/log.c
 * https://github.com/rxi/log.c
 *
 * rxi/log.c already gives you log_trace/log_debug/log_info/log_warn/
 * log_error/log_fatal as ready-to-use macros, so this wrapper does NOT
 * re-invent those. Instead it takes care of the setup boilerplate that
 * every project ends up writing by hand:
 *
 *   - one-call init (console + optional log file, with levels for each)
 *   - a portable mutex so logging is safe from multiple threads
 *   - clean shutdown that closes the log file
 *   - a runtime toggle for console verbosity
 *
 * Usage:
 *
 *   #include "logger.h"
 *
 *   int main(void) {
 *       logger_config_t cfg = {
 *           .log_file_path = "app.log",
 *           .console_level = LOG_INFO,
 *           .file_level    = LOG_TRACE,
 *           .quiet         = false,
 *       };
 *       if (!logger_init(&cfg)) {
 *           return 1;
 *       }
 *
 *       log_info("app starting up");
 *       log_warn("disk space at %d%%", 90);
 *       log_error("failed to open %s", "config.json");
 *
 *       logger_shutdown();
 *       return 0;
 *   }
 *
 * NOTE on color: rxi/log.c only colors output when the *library itself*
 * is compiled with -DLOG_USE_COLOR (see vendor/log.c/src/log.h). It is
 * not a runtime switch. See README.md for how to enable it.
 */

#ifndef LOGGER_H
#define LOGGER_H

#include <stdbool.h>
#include "log.h" /* rxi/log.c — provides log_trace/.../log_fatal, LOG_* level constants */

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    const char *log_file_path; /* NULL = no file logging */
    int console_level;         /* e.g. LOG_INFO — messages below this are hidden on stderr */
    int file_level;            /* e.g. LOG_TRACE — messages below this are hidden in the file */
    bool quiet;                /* true = suppress stderr entirely (file logging still works) */
} logger_config_t;

/* Initializes console + optional file logging and installs the thread lock.
 * Safe to call once at program startup. Returns false if the log file
 * could not be opened. */
bool logger_init(const logger_config_t *config);

/* Same as logger_init(), but with sane defaults: console only, INFO level. */
bool logger_init_default(void);

/* Closes the log file (if any) and releases the mutex. Call once at exit. */
void logger_shutdown(void);

/* Change how much is printed to stderr at runtime (e.g. toggle a --verbose flag). */
void logger_set_console_level(int level);

#ifdef __cplusplus
}
#endif

#endif /* LOGGER_H */
