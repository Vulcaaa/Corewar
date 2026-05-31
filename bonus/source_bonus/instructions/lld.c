/*
** EPITECH PROJECT, 2025
** Corewar instruction
** File description:
** ld
*/

#include "bonus.h"

int get_value1_lld(vm_t *vm, champion_t *champion, int offset, int type)
{
    int tmp_offset = 0;
    int addr = 0;

    if (type == T_DIR) {
        return read_signed_bytes(vm,
            (champion->pc + offset) % MEM_SIZE, DIR_SIZE);
    } else {
        tmp_offset = read_signed_bytes(vm,
            (champion->pc + offset) % MEM_SIZE, IND_SIZE);
        addr = (champion->pc + tmp_offset) % MEM_SIZE;
        if (addr < 0)
            addr += MEM_SIZE;
        addr %= MEM_SIZE;
        return read_bytes(vm, addr, REG_SIZE);
    }
}

int lld(champion_t *champion, vm_t *vm)
{
    int coding_byte = vm->memory[(champion->pc + 1) % MEM_SIZE];
    int types[3] = {0};
    int offset = 2;
    int reg = 0;
    int value1 = 0;

    get_param_types(coding_byte, types);
    value1 = get_value1_lld(vm, champion, offset, types[0]);
    update_offset(&offset, types[0], DIR_SIZE);
    reg = vm->memory[(champion->pc + offset) % MEM_SIZE];
    if (reg < 1 || reg > REG_NUMBER)
        return 0;
    offset += 1;
    write_int_to_register(champion->registers[reg - 1], value1);
    champion->carry = (value1 == 0) ? 1 : 0;
    champion->pc = (champion->pc + offset) % MEM_SIZE;
    return 0;
}
