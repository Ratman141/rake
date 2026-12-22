#include <sodium.h>
#include <sodium/crypto_hash_sha256.h>
#include <sqlite3.h>
#include <stdio.h>
#include <string.h>
#include "include/error.h"
#include "include/hash.h"

//Copy of the same function from build.c
static int callback(void *NotUsed, int argc, char **argv, char **col) {
   int i;
   for(i = 0; i<argc; i++) {
      printf("%s = %s\n", col[i], argv[i] ? argv[i] : "NULL");
   }
   printf("\n");
   return 0;
}

int hash_file(const char* filename, unsigned char* HASH){
    FILE* file;
    file = fopen(filename, "rb");
    if(file == NULL){
        error("Could not open %s to hash.", filename);
        exit(1);
    }

    size_t bytes_read;
    unsigned char buffer[4096];

    //Hash
    crypto_hash_sha256_state state;
    crypto_hash_sha256_init(&state);
    while((bytes_read = fread(buffer, 1, sizeof(buffer), file)) > 0){
        crypto_hash_sha256_update(&state, buffer, bytes_read);
    }
    if(ferror(file)){
        fclose(file);
        exit(-1);
    }
    fclose(file);
    return crypto_hash_sha256_final(&state, HASH);
}

int check_hash(const char* filename){
    unsigned char hash1[crypto_hash_sha256_BYTES] = {0};
    hash_file(filename, hash1);
    sqlite3* db = NULL;
    int result = sqlite3_open("build/cache/pitchfork.db", &db);
    if(result != SQLITE_OK){
        error("Cannot open databse.");
        printf("[DB ERROR] %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        exit(EXIT_FAILURE);
    }
    const char* sql = "SELECT hash FROM file_data WHERE path = ?1";
    sqlite3_stmt* stmt = NULL;
    result = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    if (result != SQLITE_OK) {
        error("SQL error: %s", sqlite3_errmsg(db));
        sqlite3_close(db);
        return -1;
    }
    sqlite3_bind_text(stmt, 1, filename, -1, NULL);
    result = sqlite3_step(stmt);
    int modified;
    if(result == SQLITE_DONE){
        modified = 1;
    }
    else if(result == SQLITE_ROW){
        const void* hash2 = sqlite3_column_blob(stmt, 0);
        int size = sqlite3_column_bytes(stmt, 0);
        modified = (size != crypto_hash_sha256_bytes() || sodium_memcmp(hash1, hash2, crypto_hash_sha256_bytes()) != 0);
    }
    else{
        error("SQL error: %s", sqlite3_errmsg(db));
        modified = -1;
    }
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return modified;
}