/*
** EPITECH PROJECT, 2025
** corewar
** File description:
** getdfgh
*/

#include "bonus.h"

int get_value_signed(vm_t *vm, champion_t *champ, int offset, int type)
{
    int reg = 0;
    int addr = 0;
    int new_offset = champ->pc + offset;

    if (type == T_REG) {
        reg = vm->memory[new_offset % MEM_SIZE];
        if (reg < 1 || reg > REG_NUMBER)
            return 0;
        return read_int_from_register(champ->registers[reg - 1]);
    } else if (type == T_DIR)
        return read_signed_bytes(vm, new_offset % MEM_SIZE, DIR_SIZE);
    else {
        new_offset = read_signed_bytes(vm, new_offset % MEM_SIZE, IND_SIZE);
        addr = (champ->pc + (new_offset % IDX_MOD)) % MEM_SIZE;
        addr = (addr < 0) ? addr + MEM_SIZE : addr;
        addr %= MEM_SIZE;
        return read_bytes(vm, addr, REG_SIZE);
    }
}

int get_value(vm_t *vm, champion_t *champ, int offset, int type)
{
    int reg = 0;
    int addr = 0;
    int new_offset = champ->pc + offset;

    if (type == T_REG) {
        reg = vm->memory[new_offset % MEM_SIZE];
        if (reg < 1 || reg > REG_NUMBER)
            return 0;
        return read_int_from_register(champ->registers[reg - 1]);
    } else if (type == T_DIR)
        return read_bytes(vm, new_offset % MEM_SIZE, DIR_SIZE);
    else {
        new_offset = read_bytes(vm, new_offset % MEM_SIZE, IND_SIZE);
        addr = (champ->pc + (new_offset % IDX_MOD)) % MEM_SIZE;
        addr = (addr < 0) ? addr + MEM_SIZE : addr;
        addr %= MEM_SIZE;
        return read_bytes(vm, addr, REG_SIZE);
    }
}

void update_offset(int *offset, int type, int dir_size)
{
    switch (type) {
    case 0b01:
        *offset += 1;
        break;
    case 0b10:
        *offset += dir_size;
        break;
    case 0b11:
        *offset += 2;
        break;
    default:
        break;
    }
    return;
}

void get_param_types(int coding_byte, int types[3])
{
    types[0] = (coding_byte >> 6) & 0b11;
    types[1] = (coding_byte >> 4) & 0b11;
    types[2] = (coding_byte >> 2) & 0b11;
}
