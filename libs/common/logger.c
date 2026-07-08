#include "logger.h"
#include <stdio.h>

#ifdef _WIN32
  #include <windows.h>
  static CRITICAL_SECTION g_log_mutex;
  static bool g_mutex_ready = false;
#else
  #include <pthread.h>
  static pthread_mutex_t g_log_mutex = PTHREAD_MUTEX_INITIALIZER;
#endif

static FILE *g_log_file = NULL;

/* Matches the log_LockFn signature expected by log_set_lock(). */
static void logger_lock(bool lock, void *udata) {
    (void)udata;
#ifdef _WIN32
    if (lock) EnterCriticalSection(&g_log_mutex);
    else LeaveCriticalSection(&g_log_mutex);
#else
    if (lock) pthread_mutex_lock(&g_log_mutex);
    else pthread_mutex_unlock(&g_log_mutex);
#endif
}

bool logger_init(const logger_config_t *config) {
    if (!config) {
        return false;
    }

#ifdef _WIN32
    if (!g_mutex_ready) {
        InitializeCriticalSection(&g_log_mutex);
        g_mutex_ready = true;
    }
#endif

    log_set_lock(logger_lock, NULL);
    log_set_quiet(config->quiet);
    log_set_level(config->console_level);

    if (config->log_file_path) {
        g_log_file = fopen(config->log_file_path, "a");
        if (!g_log_file) {
            fprintf(stderr, "logger: could not open log file '%s'\n", config->log_file_path);
            return false;
        }
        if (log_add_fp(g_log_file, config->file_level) < 0) {
            fprintf(stderr, "logger: log_add_fp() failed for '%s'\n", config->log_file_path);
            fclose(g_log_file);
            g_log_file = NULL;
            return false;
        }
    }

    return true;
}

bool logger_init_default(void) {
    logger_config_t cfg = {
        .log_file_path = NULL,
        .console_level = LOG_INFO,
        .file_level = LOG_TRACE,
        .quiet = false,
    };
    return logger_init(&cfg);
}

void logger_shutdown(void) {
    if (g_log_file) {
        fclose(g_log_file);
        g_log_file = NULL;
    }
#ifdef _WIN32
    if (g_mutex_ready) {
        DeleteCriticalSection(&g_log_mutex);
        g_mutex_ready = false;
    }
#endif
}

void logger_set_console_level(int level) {
    log_set_level(level);
}
