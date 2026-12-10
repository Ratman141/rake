#ifndef ERROR_H
#define ERROR_H

void error(const char *message, ...);
void precise_error(const char *message, int argc, char *argv[]);

void warning(const char *message, ...);
void success(const char *message, ...);

#endif