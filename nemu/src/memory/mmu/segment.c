#include "cpu/cpu.h"
#include "memory/memory.h"

// return the linear address from the virtual address and segment selector
uint32_t segment_translate(uint32_t offset, uint8_t sreg)
{
#ifdef IA32_SEG
	return cpu.segReg[sreg].base + offset;
#else
	return offset;
#endif
}

// load the invisible part of a segment register
void load_sreg(uint8_t sreg)
{
#ifdef IA32_SEG
	SegReg *sr = &cpu.segReg[sreg];
	SegDesc segdesc;
	uint32_t gdt_off, limit;

	// only the GDT is supported here (ti == 0)
	assert(!sr->ti);

	gdt_off = sr->index * 8;
	assert(gdt_off + 7 <= cpu.gdtr.limit);
	segdesc.val[0] = laddr_read(cpu.gdtr.base + gdt_off, 4);
	segdesc.val[1] = laddr_read(cpu.gdtr.base + gdt_off + 4, 4);

	assert(segdesc.present);

	sr->base = (segdesc.base_31_24 << 24) |
			   (segdesc.base_23_16 << 16) |
			   segdesc.base_15_0;

	limit = (segdesc.limit_19_16 << 16) | segdesc.limit_15_0;
	if (segdesc.granularity)
		limit = (limit << 12) | 0xfff;
	sr->limit = limit;

	sr->type = segdesc.type | (segdesc.segment_type << 4);
	sr->privilege_level = segdesc.privilege_level;
	sr->soft_use = segdesc.soft_use;
#endif
}
