#include <stdio.h>
#include "include/error.h"

void error(const char *message){
    fprintf(stderr, "[ERROR] %s\n", message);
    return;
}
void precise_error(const char *message, int argc, char *argv[]){
    fprintf(stderr, "[ERROR] %s: ", message);
    for(int i = 0; i < argc; i++){
        fprintf(stderr, "%s ", argv[i]);
    }
    fprintf(stderr, "\n");
}

void warning(const char *message){
    fprintf(stderr, "[WARNING] %s\n", message);
}

void success(const char *message){
    fprintf(stderr, "[SUCCESS] %s\n", message);
}