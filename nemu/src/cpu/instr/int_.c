#include "cpu/intr.h"
#include "cpu/instr.h"

/*
Put the implementations of `int' instructions here.

Special note for `int': please use the instruction name `int_' instead of `int'.
*/

make_instr_func(int_)
{
    OPERAND imm;
    imm.type = OPR_IMM;
    imm.sreg = SREG_CS;
    imm.data_size = 8;
    imm.addr = eip + 1;

    operand_read(&imm);
    uint8_t intr_no = sign_ext(imm.val, imm.data_size);

    print_asm_1("int", "", 1 + imm.data_size / 8, &imm);

    assert(intr_no == 0x80); // NEMU only support "int 0x80".
    raise_sw_intr(intr_no);

    return 0;
}