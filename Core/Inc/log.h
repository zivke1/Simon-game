#ifndef LOG_H
#define LOG_H

/* Set to 0 to remove the log from the program (saves space and battery) */
#define LOG_ENABLED 1

#if LOG_ENABLED
void logMessage(const char *format, ...) __attribute__((format(printf, 1, 2)));
#else
#define logMessage(...) ((void)0)
#endif

#endif /* LOG_H */
