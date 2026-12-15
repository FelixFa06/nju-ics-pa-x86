#include "cpu/instr.h"
#include "device/port_io.h"
/*
Put the implementations of `out' instructions here.
*/
static void instr_execute_out(OPERAND *port, OPERAND *data)
{
    operand_read(port);
    operand_read(data);
    pio_write(port->val & 0xffff, data->data_size / 8, data->val);
}

make_instr_func(out_a2i_b)
{
    OPERAND port, data;

    data.type = OPR_REG;
    data.addr = REG_AL;
    data.data_size = 8;

    port.type = OPR_IMM;
    port.sreg = SREG_CS;
    port.addr = eip + 1;
    port.data_size = 8;

    instr_execute_out(&port, &data);

    print_asm_2("out", "b", 2, &data, &port);
    return 2;
}

make_instr_func(out_a2i_v)
{
    OPERAND port, data;

    data.type = OPR_REG;
    data.addr = REG_AL;
    data.data_size = data_size;

    port.type = OPR_IMM;
    port.sreg = SREG_CS;
    port.addr = eip + 1;
    port.data_size = 8;

    instr_execute_out(&port, &data);

    print_asm_2("out", data.data_size == 16 ? "w" : "l", 2, &data, &port);
    return 2;
}

make_instr_func(out_a2d_b)
{
    OPERAND port, data;

    port.type = OPR_REG;
    port.addr = REG_DX;
    port.data_size = 16;

    data.type = OPR_REG;
    data.addr = REG_AL;
    data.data_size = 8;

    instr_execute_out(&port, &data);

    print_asm_2("out", "b", 1, &data, &port);
    return 1;
}

make_instr_func(out_a2d_v)
{
    OPERAND port, data;

    port.type = OPR_REG;
    port.addr = REG_DX;
    port.data_size = 16;

    data.type = OPR_REG;
    data.addr = REG_AL;
    data.data_size = data_size;

    instr_execute_out(&port, &data);

    print_asm_2("out", data.data_size == 16 ? "w" : "l", 1, &data, &port);
    return 1;
}
