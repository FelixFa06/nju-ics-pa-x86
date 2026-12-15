#include "nemu.h"
#include "cpu/cpu.h"
#include "memory/memory.h"
#include "device/mm_io.h"
#include <memory.h>
#include <stdio.h>

uint8_t hw_mem[MEM_SIZE_B];

uint32_t hw_mem_read(paddr_t paddr, size_t len)
{
	uint32_t ret = 0;
	memcpy(&ret, hw_mem + paddr, len);
	return ret;
}

void hw_mem_write(paddr_t paddr, size_t len, uint32_t data)
{
	memcpy(hw_mem + paddr, &data, len);
}

uint32_t paddr_read(paddr_t paddr, size_t len)
{
#ifdef HAS_DEVICE_VGA
	int map_no = is_mmio(paddr);
	if (map_no != -1)
		return mmio_read(paddr, len, map_no);
#endif
#ifdef CACHE_ENABLED
	return cache_read(paddr, len);
#else
	return hw_mem_read(paddr, len);
#endif
}

void paddr_write(paddr_t paddr, size_t len, uint32_t data)
{
#ifdef HAS_DEVICE_VGA
	int map_no = is_mmio(paddr);
	if (map_no != -1)
	{
		mmio_write(paddr, len, data, map_no);
		return;
	}
#endif
#ifdef CACHE_ENABLED
	cache_write(paddr, len, data);
#else
	hw_mem_write(paddr, len, data);
#endif
}

uint32_t laddr_read(laddr_t laddr, size_t len)
{
	assert(len == 1 || len == 2 || len == 4);
#ifndef IA32_PAGE
	return paddr_read(laddr, len);
#else
	if (!cpu.cr0.pg)
		return paddr_read(laddr, len);

	/* split the access if it crosses a page boundary */
	uint32_t page_left = PAGE_SIZE - (laddr & PAGE_MASK);
	if (len > page_left)
	{
		uint32_t low = paddr_read(page_translate(laddr), page_left);
		uint32_t high = paddr_read(page_translate(laddr + page_left), len - page_left);
		return (high << (page_left * 8)) | low;
	}
	return paddr_read(page_translate(laddr), len);
#endif
}

void laddr_write(laddr_t laddr, size_t len, uint32_t data)
{
	assert(len == 1 || len == 2 || len == 4);
#ifndef IA32_PAGE
	paddr_write(laddr, len, data);
#else
	if (!cpu.cr0.pg)
	{
		paddr_write(laddr, len, data);
		return;
	}

	/* split the access if it crosses a page boundary */
	uint32_t page_left = PAGE_SIZE - (laddr & PAGE_MASK);
	if (len > page_left)
	{
		uint32_t mask = (1u << (page_left * 8)) - 1;
		paddr_write(page_translate(laddr), page_left, data & mask);
		paddr_write(page_translate(laddr + page_left), len - page_left,
					data >> (page_left * 8));
		return;
	}
	paddr_write(page_translate(laddr), len, data);
#endif
}

uint32_t vaddr_read(vaddr_t vaddr, uint8_t sreg, size_t len)
{
	assert(len == 1 || len == 2 || len == 4);
#ifndef IA32_SEG
	return laddr_read(vaddr, len);
#else
	laddr_t laddr = cpu.cr0.pe ? segment_translate(vaddr, sreg) : vaddr;
	return laddr_read(laddr, len);
#endif
}

void vaddr_write(vaddr_t vaddr, uint8_t sreg, size_t len, uint32_t data)
{
	assert(len == 1 || len == 2 || len == 4);
#ifndef IA32_SEG
	laddr_write(vaddr, len, data);
#else
	laddr_t laddr = cpu.cr0.pe ? segment_translate(vaddr, sreg) : vaddr;
	laddr_write(laddr, len, data);
#endif
}

void init_mem()
{
	// clear the memory on initiation
	memset(hw_mem, 0, MEM_SIZE_B);
#ifdef CACHE_ENABLED
	init_cache(); // 初始化cache
#endif
#ifdef TLB_ENABLED
	make_all_tlb();
	init_all_tlb();
#endif
}

uint32_t instr_fetch(vaddr_t vaddr, size_t len)
{
	assert(len == 1 || len == 2 || len == 4);
	return vaddr_read(vaddr, SREG_CS, len);
}

uint8_t *get_mem_addr()
{
	return hw_mem;
}
