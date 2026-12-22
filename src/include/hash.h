#ifndef HASH_H
#define HASH_H

int hash_file(const char* filename, unsigned char* HASH);
int check_hash(const char* filename);

#endif