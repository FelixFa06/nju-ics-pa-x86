#include "cpu/intr.h"
#include "cpu/instr.h"
#include "memory/memory.h"

void raise_intr(uint8_t intr_no)
{
#ifdef IA32_INTR
	// Push EFLAGS, CS, and EIP
	cpu.esp -= 4;
	vaddr_write(cpu.esp, SREG_SS, 4, cpu.eflags.val);
	cpu.esp -= 4;
	vaddr_write(cpu.esp, SREG_SS, 4, cpu.cs.val);
	cpu.esp -= 4;
	vaddr_write(cpu.esp, SREG_SS, 4, cpu.eip);

	// Find the IDT entry using 'intr_no'
	assert(intr_no * 8 + 7 <= cpu.idtr.limit);
	uint32_t gate_addr = cpu.idtr.base + intr_no * 8;
	GateDesc gate;
	gate.val[0] = vaddr_read(gate_addr, SREG_DS, 4);
	gate.val[1] = vaddr_read(gate_addr + 4, SREG_DS, 4);
	assert(gate.present);

    // Clear IF if it is an interrupt
	if (gate.type == 0xE)
		cpu.eflags.IF = 0;

    // Set CS:EIP to the entry of the interrupt handler
	cpu.cs.val = gate.selector;
	cpu.eip = gate.offset_31_16 << 16 | gate.offset_15_0;

    // need to reload CS with load_sreg()
	load_sreg(SREG_CS);
#endif
}

void raise_sw_intr(uint8_t intr_no)
{
	// return address is the next instruction
	cpu.eip += 2;
	raise_intr(intr_no);
}
