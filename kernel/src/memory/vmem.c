#include "common.h"
#include "memory.h"
#include <string.h>

#define VMEM_ADDR 0xa0000
#define SCR_SIZE (320 * 200)
#define NR_PT ((SCR_SIZE + PT_SIZE - 1) / PT_SIZE) // number of page tables to cover the vmem

PDE *get_updir();

void create_video_mapping()
{
	/* create an identical mapping from virtual memory area
	 * [0xa0000, 0xa0000 + SCR_SIZE) to physical memeory area
	 * [0xa0000, 0xa0000 + SCR_SIZE) for user program.
	 */
	PDE *updir = get_updir();
	uint32_t pdir_idx = VMEM_ADDR / PT_SIZE;
	PTE *pt;

	if (!updir[pdir_idx].present)
	{
		static PTE vptable[NR_PTE] align_to_page;
		updir[pdir_idx].val = make_pde(va_to_pa(vptable));
		pt = vptable;
	}
	else
		pt = (PTE *)pa_to_va(updir[pdir_idx].page_frame << 12);
	
	uint32_t vpn_start = VMEM_ADDR / PAGE_SIZE;
	uint32_t nr_page = (SCR_SIZE + PAGE_SIZE - 1) / PAGE_SIZE;
	
	for(uint32_t i = 0; i < nr_page; i++)
		pt[vpn_start + i].val = make_pte(VMEM_ADDR + i * PAGE_SIZE);
}

void video_mapping_write_test()
{
	int i;
	uint32_t *buf = (void *)VMEM_ADDR;
	for (i = 0; i < SCR_SIZE / 4; i++)
	{
		buf[i] = i;
	}
}

void video_mapping_read_test()
{
	int i;
	uint32_t *buf = (void *)VMEM_ADDR;
	for (i = 0; i < SCR_SIZE / 4; i++)
	{
		assert(buf[i] == i);
	}
}

void video_mapping_clear()
{
	memset((void *)VMEM_ADDR, 0, SCR_SIZE);
}
