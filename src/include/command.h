#ifndef COMMAND_H
#define COMMAND_H

enum Commands {
    HELP,
    VERSION,
    INIT,
    BUILD,
    CLEAR,
    REBUILD,
    RUN,
    PACKAGE,
    INSTALL,
    UNINSTALL,
    PROFILES,
    ADDONS,
    CONFIG,
    INFO,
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
    F_NONE
};

struct Command {
    enum Commands command;
    enum Addon addon;
    enum Flags flag[2];
};
extern struct Command command;

void command_parser(int argc, char* argv[]);
int check_flag(int argc, char *argv[], const char short_flag[], const char long_flag[]);
int check_help(int argc, char *argv[]);

#endif