#include <stdio.h>
#include <string.h>
#include "include/command.h"
#include "include/lua_parser.h"

char no_command[] = "[Error] No command to parse.\n"
                        "Run \"--help\" for usage information.\n";

char version[] = "1.0.0";

char info[] = "Very important information";

char help_message[] = "Help message";

struct Command command = {
    .command = NONE,
    .addon = AD_NONE,
    .flag = {F_NONE, F_NONE}
};

void placeholder(void){
    return;
}

int check_flag(int argc, char *argv[], const char short_flag[], const char long_flag[]){
    for(int i = 2; i < argc; i++){
        if(strcmp(argv[i], short_flag) == 0) return 1;
        if(strcmp(argv[i], long_flag) == 0) return 1;
    }
    return 0;
}

int check_help(int argc, char *argv[]){
    if(argc == 3 && strcmp(argv[2], "--help") == 0) return 1;
    return 0;
}

void command_parser(int argc, char *argv[]){
    switch(argc){
        case 1:
            printf("%s", no_command);
            break;
        case 2:
            //Commands
            if(strcmp(argv[1], "init") == 0) {
                if(check_help(argc, argv)) placeholder();
                else lua_init();
            }
            else if(strcmp(argv[1], "version") == 0) printf("Version: %s", version);
            else if(strcmp(argv[1], "info") == 0) printf("%s", info);
            else if(strcmp(argv[1], "help") == 0) printf("%s", help_message);
            else if(strcmp(argv[1], "build") == 0) {
                if(check_help(argc, argv)) placeholder();
                if(check_flag(argc, argv, "-t", "--time")){

                }
                if(check_flag(argc, argv, "-v", "--verbose")){

                }
            }
            else if(strcmp(argv[1], "clear") == 0){
                if(argc == 3 && strcmp(argv[2], "preview") == 0) placeholder();
                else if(check_help(argc, argv)) placeholder();
            }
            else if(strcmp(argv[1], "rebuild") == 0) {
                if(check_help(argc, argv)) placeholder();
                if(check_flag(argc, argv, "-t", "--time")){}
                if(check_flag(argc, argv, "-v", "--verbose")){}
            }
            else if(strcmp(argv[1], "run") == 0) {
                if(check_help(argc, argv)) placeholder();
            }
            else if(strcmp(argv[1], "package") == 0) {
                if(check_help(argc, argv)) placeholder();
            }
            else if(strcmp(argv[1], "install") == 0) {
                if(check_help(argc, argv)) placeholder();
            }
            else if(strcmp(argv[1], "uninstall") == 0) {
                if(check_help(argc, argv)) placeholder();
            }
            else if(strcmp(argv[1], "profiles") == 0) {
                if(check_help(argc, argv)) placeholder();
            }
            else if(strcmp(argv[1], "config") == 0) {
                if(check_help(argc, argv)) placeholder();
            }
            else if(strcmp(argv[1], "diagnose") == 0) {
                if(check_help(argc, argv)) placeholder();
            }
            else printf("Unknown command: %s", argv[1]);
            break;
        case 3:
            if(strcmp(argv[1], "addons") == 0) {
                if(strcmp(argv[2], "list") == 0) placeholder();
                else if(strcmp(argv[2], "add") == 0) placeholder();
                else if(strcmp(argv[2], "install") == 0) placeholder();
                else if(strcmp(argv[2], "remove") == 0) placeholder();
                else if(check_help(argc, argv)) placeholder();
                else printf("Unknown command: %s", argv[2]);
            }
            else printf("Unknown command: %s %s", argv[1], argv[2]);
            break;
    }
}