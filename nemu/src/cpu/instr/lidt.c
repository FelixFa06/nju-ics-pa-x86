#include "cpu/instr.h"
/*
Put the implementations of `lidt' instructions here.
*/
static void instr_execute_1op()
{
    assert(opr_src.type == OPR_MEM);
    cpu.idtr.limit = vaddr_read(opr_src.addr, opr_src.sreg, 2);
    cpu.idtr.base = vaddr_read(opr_src.addr + 2, opr_src.sreg, 4);
}

make_instr_impl_1op(lidt, rm, l)