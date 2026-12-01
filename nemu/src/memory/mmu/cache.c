#include "memory/mmu/cache.h"
#include <stdlib.h>

#ifdef CACHE_ENABLED

// Split a physical address into offset / group index / tag
#define offset(x) ((x) & 0x3f)
#define line(x) ((x) >> 6)
#define group(x) (((x) >> 6) & 0x7)
#define tag(x) ((x) >> 9)

// Cache
CacheLine cache[CACHE_SIZE];
// DRAM
extern uint8_t hw_mem[];

uint32_t hw_mem_read(paddr_t paddr, size_t len);
void hw_mem_write(paddr_t paddr, size_t len, uint32_t data);

// init the cache
void init_cache()
{
	srand(time(0));
	for (int i = 0; i < CACHE_SIZE; i++)
		cache[i].valid = 0;
}

// write data to cache
void cache_write(paddr_t paddr, size_t len, uint32_t data)
{
	if (line(paddr) < line(paddr + len - 1))
	{
		paddr_t paddr2 = line(paddr + len - 1) << 6;
		size_t len1 = paddr2 - paddr;
		size_t len2 = len - len1;
		uint32_t data1 = data & ((1 << (8 * len1)) - 1);
		uint32_t data2 = data >> (8 * len1);
		cache_write(paddr, len1, data1);
		cache_write(paddr2, len2, data2);
		return;
	}
	uint32_t group_base = CACHE_GROUP_SIZE * group(paddr);
	for (int i = group_base; i < group_base + CACHE_GROUP_SIZE; i++)
		if (cache[i].valid && cache[i].tag == tag(paddr)) // cache hit
		{
			memcpy(cache[i].data + offset(paddr), &data, len);
			break;
		}
	hw_mem_write(paddr, len, data); // write through
}

// read data from cache
uint32_t cache_read(paddr_t paddr, size_t len)
{
	if (line(paddr) < line(paddr + len - 1))
	{
		paddr_t paddr2 = line(paddr + len - 1) << 6;
		size_t len1 = paddr2 - paddr;
		size_t len2 = len - len1;
		uint32_t data1 = cache_read(paddr, len1);
		uint32_t data2 = cache_read(paddr2, len2);
		return data2 << (8 * len1) | data1;
	}
	uint32_t group_base = CACHE_GROUP_SIZE * group(paddr);
	uint32_t ret = 0;
	for (int i = group_base; i < group_base + CACHE_GROUP_SIZE; i++)
		if (cache[i].valid && cache[i].tag == tag(paddr)) // cache hit
		{
			memcpy(&ret, cache[i].data + offset(paddr), len);
			return ret;
		}
	// cache miss
	ret = hw_mem_read(paddr, len);
	paddr_t block_addr = line(paddr) << 6;
	uint32_t index = -1;
	for (int i = group_base; i < group_base + CACHE_GROUP_SIZE; i++)
		if (!cache[i].valid)
		{
			index = i;
			break;
		}
	if (index == -1) // random subtitution
		index = group_base + rand() % CACHE_GROUP_SIZE;
	memcpy(cache[index].data, hw_mem + block_addr, CACHE_BLOCK_SIZE);
	cache[index].tag = tag(block_addr);
	cache[index].valid = 1;
	return ret;
}

#endif
