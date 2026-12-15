#include "cpu/instr.h"
#include "device/port_io.h"
/*
Put the implementations of `in' instructions here.
*/
static void instr_execute_in(OPERAND *port, OPERAND *data)
{
    operand_read(port);
    data->val = pio_read(port->val & 0xffff, data->data_size / 8);
    operand_write(data);
}

make_instr_func(in_i2a_b)
{
    OPERAND port, data;

    port.type = OPR_IMM;
    port.sreg = SREG_CS;
    port.addr = eip + 1;
    port.data_size = 8;

    data.type = OPR_REG;
    data.addr = REG_AL;
    data.data_size = 8;

    instr_execute_in(&port, &data);

    print_asm_2("in", "b", 2, &port, &data);
    return 2;
}

make_instr_func(in_i2a_v)
{
    OPERAND port, data;

    port.type = OPR_IMM;
    port.sreg = SREG_CS;
    port.addr = eip + 1;
    port.data_size = 8;

    data.type = OPR_REG;
    data.addr = REG_AL;
    data.data_size = data_size;

    instr_execute_in(&port, &data);

    print_asm_2("in", data.data_size == 16 ? "w" : "l", 2, &port, &data);
    return 2;
}

make_instr_func(in_d2a_b)
{
    OPERAND port, data;

    port.type = OPR_REG;
    port.addr = REG_DX;
    port.data_size = 16;

    data.type = OPR_REG;
    data.addr = REG_AL;
    data.data_size = 8;

    instr_execute_in(&port, &data);

    print_asm_2("in", "b", 1, &port, &data);
    return 1;
}

make_instr_func(in_d2a_v)
{
    OPERAND port, data;

    port.type = OPR_REG;
    port.addr = REG_DX;
    port.data_size = 16;

    data.type = OPR_REG;
    data.addr = REG_AL;
    data.data_size = data_size;

    instr_execute_in(&port, &data);

    print_asm_2("in", data.data_size == 16 ? "w" : "l", 1, &port, &data);
    return 1;
}
