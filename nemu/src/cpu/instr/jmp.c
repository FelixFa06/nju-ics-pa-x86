#include "cpu/instr.h"

make_instr_func(jmp_near)
{
        OPERAND rel;
        rel.type = OPR_IMM;
        rel.sreg = SREG_CS;
        rel.data_size = data_size;
        rel.addr = eip + 1;

        operand_read(&rel);

        int offset = sign_ext(rel.val, data_size);
        // thank Ting Xu from CS'17 for finding this bug
        print_asm_1("jmp", "", 1 + data_size / 8, &rel);

        cpu.eip += offset;

        return 1 + data_size / 8;
}

make_instr_func(jmp_short)
{
        OPERAND rel;
        rel.type = OPR_IMM;
        rel.sreg = SREG_CS;
        rel.data_size = 8;
        rel.addr = eip + 1;

        operand_read(&rel);

        int offset = sign_ext(rel.val, rel.data_size);
        print_asm_1("jmp", "", 1 + rel.data_size / 8, &rel);

        cpu.eip += offset;

        return 1 + rel.data_size / 8;
}

make_instr_func(jmp_near_indirect)
{
        OPERAND rm;
        int len = 1;
        rm.data_size = data_size;
        len += modrm_rm(eip + 1, &rm);

        operand_read(&rm);

        print_asm_1("jmp", "", len, &rm);

        cpu.eip = rm.val;

        return 0;
}

make_instr_func(jmp_far)
{
        OPERAND rel, sel;
        rel.type = OPR_IMM;
        rel.sreg = SREG_CS;
        rel.data_size = data_size;
        rel.addr = eip + 1;

        sel.type = OPR_IMM;
        sel.sreg = SREG_CS;
        sel.data_size = 16;
        sel.addr = eip + 1 + rel.data_size / 8;

        operand_read(&rel);
        operand_read(&sel);

        print_asm_2("ljmp", "", 3 + data_size / 8, &rel, &sel);

#ifdef IA32_SEG
        cpu.segReg[SREG_CS].val = sel.val;
        load_sreg(SREG_CS);
#endif
        cpu.eip = rel.val;

        return 0;
}

make_instr_func(jmp_far_indirect)
{
        OPERAND rm;
        int len = 1;
        rm.data_size = data_size;
        len += modrm_rm(eip + 1, &rm);
        assert(rm.type == OPR_MEM);

        uint32_t offset = vaddr_read(rm.addr, rm.sreg, data_size / 8);
        uint16_t selector = vaddr_read(rm.addr + data_size / 8, rm.sreg, 2);

        print_asm_1("ljmp", "", len, &rm);

#ifdef IA32_SEG
        cpu.segReg[SREG_CS].val = selector;
        load_sreg(SREG_CS);
#endif
        cpu.eip = offset;

        return 0;
}