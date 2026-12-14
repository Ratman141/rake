#include <stdlib.h>
#include <stdint.h>
#include "include/hash.h"

uint32_t rotr(uint32_t x, unsigned int n){
    return ((x>>n) | (x<<(32-n)));
}

uint32_t ch(uint32_t x, uint32_t y, uint32_t z){
    return ((x&y)^(~x&z));
}

uint32_t maj(uint32_t x, uint32_t y, uint32_t z){
    return ((x&y)^(x&z)^(y&z));
}

uint32_t shr(uint32_t x, unsigned int n){
    return x>>n;
}

uint32_t sigma0(uint32_t x){
    return (rotr(x, 7)^rotr(x, 18)^shr(x, 3));
}

uint32_t sigma1(uint32_t x){
    return (rotr(x, 17)^rotr(x, 19)^shr(x, 10));
}

uint32_t sum0(uint32_t x){
    return (rotr(x, 2)^rotr(x,13)^rotr(x,22));
}

uint32_t sum1(uint32_t x){
    return (rotr(x, 6)^rotr(x, 11)^rotr(x, 25));
}

void padding(const uint8_t *message, size_t length, uint8_t **output, size_t *output_len){
    unsigned int L = sizeof(message) * 8;
    
}

void *hash(const uint8_t *message, size_t length, uint8_t output[32]){

}