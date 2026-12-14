#include <stdlib.h>
#include <stdio.h>
#include <sys/stat.h>
#include <sqlite3.h>
#include "include/build.h"
#include "include/error.h"

int check_directory(const char *directory){
    struct stat status;
    return stat(directory, &status) == 0 && S_ISDIR(status.st_mode);
}

// I kind of copied it from some tutorial website and know nothing about it.
// Hopefully chatgpt is right that it's nothing to be worried about...
static int callback(void *NotUsed, int argc, char **argv, char **col) {
   int i;
   for(i = 0; i<argc; i++) {
      printf("%s = %s\n", col[i], argv[i] ? argv[i] : "NULL");
   }
   printf("\n");
   return 0;
}

void create_build_directory(){
    if(!check_directory("build")){
        int build = mkdir("build", 0755);
        if(build == 0){
            success("Created build/ directory!");
        }
        else{
            error("Could not create build/ directory.");
            exit(EXIT_FAILURE);
        }
    }   

    if(!check_directory("build/bin")){
        int bin = mkdir("build/bin", 0755);
        if(bin == 0){
            success("Created bin/ directory!");
        }
        else{
            error("Could not create bin/ directory.");
            exit(EXIT_FAILURE);
        }
    }

    if(!check_directory("build/cache")){
        int cache = mkdir("build/cache", 0755);
        if(cache == 0){
            success("Created cache/ directory!");
        }
        else{
            error("Could not create cache/ directory.");
            exit(EXIT_FAILURE);
        }
    }

    if(!check_directory("build/cache/obj")){
        int obj = mkdir("build/cache/obj", 0755);
        if(obj == 0){
            success("Created obj/ directory!");
        }
        else{
            error("Could not create obj/ directory.");
            exit(EXIT_FAILURE);
        }
    }
    // Create timestamps.txt files when it does not exist
    FILE* file;
    file = fopen("build/cache/timestamps.txt", "a");
    if(file == NULL){
        error("Could not open timestamps.txt.");
        exit(EXIT_FAILURE);
    }
    fclose(file);
    success("Created timestamps.txt!");

    // Create file database
    sqlite3 *db = NULL;
    int result = sqlite3_open("build/cache/pitchfork.db", &db);
    if(result != SQLITE_OK){
        error("Cannot open databse.");
        printf("[DB ERROR] %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        exit(EXIT_FAILURE);
    }
    success("Created database succesfully!");

    const char* sql = "CREATE TABLE IF NOT EXISTS file_data("
    "id INTEGER PRIMARY KEY AUTOINCREMENT NOT NULL,"
    "path TEXT NOT NULL,"
    "hash TEXT NOT NULL,"
    "created_at INTEGER NOT NULL,"
    "last_modification INTEGER NOT NULL,"
    "obj_path TEXT NOT NULL,"
    "compile_time INTEGER,"
    "file_size INTEGER,"
    "last_build_hash TEXT"
    ")";
    char* errmsg;
    result = sqlite3_exec(db, sql, callback, NULL, &errmsg);

    if(result != SQLITE_OK){
        error("%s", errmsg);
        sqlite3_free(errmsg);
    }
    success("Created table succesfully!");
    sqlite3_close(db);
}