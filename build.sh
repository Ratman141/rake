#!/bin/bash
clang -Wall -Wextra src/main.c src/lua_parser.c src/command.c src/build.c src/error.c src/hash.c -o rake -lsqlite3 -lsodium
