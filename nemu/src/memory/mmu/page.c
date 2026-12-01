#include "cpu/cpu.h"
#include "memory/memory.h"

#define PTXSHIFT 12
#define PDXSHIFT 22
#define offset(x) ((x) & PAGE_MASK)
#define page(x) (((x) >> PTXSHIFT) & (NR_PTE - 1))
#define dir(x) (((x) >> PDXSHIFT) & (NR_PDE - 1))

// translate from linear address to physical address
paddr_t page_translate(laddr_t laddr)
{
#ifndef TLB_ENABLED
	PDE pde;
	pde.val = paddr_read(cpu.cr3.pd_base << PTXSHIFT | dir(laddr) * 4, 4);
	assert(pde.present);

	PTE pte;
	pte.val = paddr_read(pde.page_frame << PTXSHIFT | page(laddr) * 4, 4);
	assert(pte.present);

	return pte.page_frame << PTXSHIFT | offset(laddr);
#else
	return tlb_read(laddr) | (laddr & PAGE_MASK);
#endif
}
