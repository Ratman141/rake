#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "include/command.h"

char no_command[] = "[Error] No command to parse.\n"
                        "Run \"--help\" for usage information.\n";

char version[] = "1.0.0";

char info[] = "Very important information";

char help_message[] = "Help message";

struct Command command = {
    .command = NONE,
    .addon = AD_NONE,
    .flag = {F_NONE, F_NONE, F_NONE}
};

int check_flag(int argc, char *argv[], const char short_flag[], const char long_flag[]){
    for(int i = 2; i < argc; i++){
        if(strcmp(argv[i], short_flag) == 0) return 1;
        if(strcmp(argv[i], long_flag) == 0) return 1;
    }
    return 0;
}

int check_help(int argc, char *argv[]){
    for(int i = 2; i < argc; i++){
        if(strcmp(argv[i], "--help") == 0) return 1;
        if(strcmp(argv[i], "-h") == 0) return 1;
    }
    return 0;
}

void command_parser(int argc, char *argv[]){
    if(argc == 1){
        printf("%s", no_command);
        exit(1);
    }
    else{
        //Commands
        if(strcmp(argv[1], "version") == 0) {
            printf("Version: %s", version);
            exit(0);
        }
        else if(strcmp(argv[1], "info") == 0) {
            printf("%s", info);
            exit(0);
        }
        else if(strcmp(argv[1], "help") == 0) {
            printf("%s", help_message);
            exit(0);
        }
        if(strcmp(argv[1], "init") == 0) {
            command.command = INIT;
        }
        else if(strcmp(argv[1], "build") == 0) {
            command.command = BUILD;
        }
        else if(strcmp(argv[1], "clear") == 0){
            command.command = CLEAR;
        }
        else if(strcmp(argv[1], "rebuild") == 0) {
            command.command = REBUILD;
        }
        else if(strcmp(argv[1], "run") == 0) {
            command.command = RUN;
        }
        else if(strcmp(argv[1], "package") == 0) {
            command.command = PACKAGE;
        }
        else if(strcmp(argv[1], "install") == 0) {
            command.command = INSTALL;
        }
        else if(strcmp(argv[1], "uninstall") == 0) {
            command.command = UNINSTALL;
        }
        else if(strcmp(argv[1], "profiles") == 0) {
            command.command = PROFILES;
        }
        else if(strcmp(argv[1], "config") == 0) {
            command.command = CONFIG;
        }
        else if(strcmp(argv[1], "diagnose") == 0) {
            command.command = DIAGNOSE;
        }
        else if(strcmp(argv[1], "addons") == 0) {
            command.command = ADDONS;
        }
        else {
            printf("Unknown command: %s", argv[1]);
            exit(1);
        }
    }
}

void arg_parser(int argc, char* argv[]){
    if(argc <= 2){
        return;
    }
    if(check_help(argc, argv)) command.flag[FLAG_HELP] = F_HELP;
    if(command.command == CLEAR){
        if(argc == 3 && strcmp(argv[2], "preview") == 0) command.flag[0] = F_PREVIEW;
    }
    else if(command.command == ADDONS){
        if(strcmp(argv[2], "list") == 0) command.addon = AD_LIST;
        else if(strcmp(argv[2], "add") == 0) command.addon = AD_ADD;
        else if(strcmp(argv[2], "install") == 0) command.addon = AD_INSTALL;
        else if(strcmp(argv[2], "remove") == 0) command.addon = AD_REMOVE;
        else printf("Unknown command: %s", argv[2]);
    }
    else if(command.command == BUILD || command.command == REBUILD){
        if(check_flag(argc, argv, "-t", "--time")){
            if(command.flag[FLAG_PRIMARY] == F_NONE) command.flag[FLAG_PRIMARY] = F_TIME;
            else command.flag[FLAG_SECONDARY] = F_TIME;
        }
        if(check_flag(argc, argv, "-v", "--verbose")){
            if(command.flag[FLAG_PRIMARY] == F_NONE) command.flag[FLAG_PRIMARY] = F_VERBOSE;
            else command.flag[FLAG_SECONDARY] = F_VERBOSE;
        }
    }
}