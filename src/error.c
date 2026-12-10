#include <stdio.h>
#include <stdarg.h>
#include "include/error.h"

void error(const char *message, ...){
    va_list args;
    va_start(args, message);
    fprintf(stderr, "[ERROR] ");
    vfprintf(stderr, message, args);
    va_end(args);
    fprintf(stderr, "\n");
    return;
}

void warning(const char *message, ...){
    va_list args;
    va_start(args, message);
    fprintf(stderr, "[WARNING] ");
    vfprintf(stderr, message, args);
    va_end(args);
    fprintf(stderr, "\n");
    return;
}

void success(const char *message, ...){
    va_list args;
    va_start(args, message);
    fprintf(stderr, "[SUCCESS] ");
    vfprintf(stderr, message, args);
    va_end(args);
    fprintf(stderr, "\n");
    return;
}