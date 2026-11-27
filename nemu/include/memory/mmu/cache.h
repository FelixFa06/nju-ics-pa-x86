#ifndef __CACHE_H__
#define __CACHE_H__

#include "nemu.h"

#ifdef CACHE_ENABLED

#define CACHE_BLOCK_SIZE 64
#define CACHE_SIZE 1024
#define CACHE_GROUP_SIZE 128
#define offset(x) ((x) & 0x3f)
#define line(x) ((x) >> 6)
#define group(x) (((x) >> 6) & 0x7)
#define tag(x) ((x) >> 9)

// Single line of cache
typedef struct
{
    uint32_t valid : 1;
    uint32_t tag : 23;
    uint8_t data[CACHE_BLOCK_SIZE];
} CacheLine;

// init the cache
void init_cache();

// write data to cache
void cache_write(paddr_t paddr, size_t len, uint32_t data);

// read data from cache
uint32_t cache_read(paddr_t paddr, size_t len);

#endif

#endif
