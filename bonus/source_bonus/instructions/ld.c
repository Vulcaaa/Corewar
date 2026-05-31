/*
** EPITECH PROJECT, 2025
** Corewar instruction
** File description:
** ld
*/

#include "bonus.h"

int get_value_ld(vm_t *vm, champion_t *champ, int offset, int type)
{
    int addr = 00;
    int new_offset = champ->pc + offset;

    if (type == T_DIR)
        return read_signed_bytes(vm, new_offset % MEM_SIZE, DIR_SIZE);
    else {
        new_offset = read_signed_bytes(vm, new_offset % MEM_SIZE, IND_SIZE);
        addr = (champ->pc + (new_offset % IDX_MOD)) % MEM_SIZE;
        addr = (addr < 0) ? addr + MEM_SIZE : addr;
        addr %= MEM_SIZE;
        return read_bytes(vm, addr, REG_SIZE);
    }
}

int ld_op(champion_t *champion, vm_t *vm)
{
    int coding_byte = vm->memory[(champion->pc + 1) % MEM_SIZE];
    int types[3] = {0};
    int offset = 2;
    int reg = 0;
    int value1 = 0;

    get_param_types(coding_byte, types);
    value1 = get_value_ld(vm, champion, offset, types[0]);
    update_offset(&offset, types[0], DIR_SIZE);
    reg = vm->memory[(champion->pc + offset) % MEM_SIZE];
    offset += 1;
    if (reg < 1 || reg > REG_NUMBER)
        return 0;
    if (reg >= 1 && reg <= REG_NUMBER) {
        write_bytes(champion->registers[reg - 1], value1, REG_SIZE);
        champion->carry = (value1 == 0) ? 1 : 0;
    }
    champion->pc = (champion->pc + offset) % MEM_SIZE;
    return 0;
}
