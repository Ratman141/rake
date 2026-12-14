#ifndef HASH_H
#define HASH_H
#include <stdint.h>
#include <stdlib.h>

uint32_t rotr(uint32_t x, unsigned int n);

uint32_t ch(uint32_t x, uint32_t y, uint32_t z);

uint32_t maj(uint32_t x, uint32_t y, uint32_t z);

uint32_t sigma0(uint32_t x);

uint32_t sigma1(uint32_t x);

uint32_t sum0(uint32_t x);

uint32_t sum1(uint32_t x);

void *hash(const uint8_t *message, size_t length, uint8_t output[32]);

#endif