#ifndef COMMAND_H
#define COMMAND_H

#define FLAG_PRIMARY 0
#define FLAG_SECONDARY 1
#define FLAG_HELP 2

enum Commands {
    BUILD,
    INIT,
    CLEAR,
    REBUILD,
    RUN,
    PACKAGE,
    INSTALL,
    UNINSTALL,
    PROFILES,
    ADDONS,
    CONFIG,
    DIAGNOSE,
    NONE
};

enum Addon {
    AD_LIST,
    AD_ADD,
    AD_INSTALL,
    AD_REMOVE,
    AD_NONE
};

enum Flags {
    F_HELP,
    F_TIME,
    F_VERBOSE,
    F_PREVIEW,
    F_NONE
};

struct Command {
    enum Commands command;
    enum Addon addon;
    enum Flags flag[3];
};
extern struct Command command;
extern char* which_help;

void command_parser(int argc, char* argv[]);
void arg_parser(int argc, char* argv[]);
int check_flag(int argc, char *argv[], const char short_flag[], const char long_flag[]);
int check_help(int argc, char *argv[]);

#endif