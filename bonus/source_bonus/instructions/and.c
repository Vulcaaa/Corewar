/*
** EPITECH PROJECT, 2025
** Corewar instruction
** File description:
** and
*/

#include "bonus.h"

static void write_and_assign(
    champion_t *champion, int reg_dest, int result, int offset)
{
    write_int_to_register(champion->registers[reg_dest - 1], result);
    champion->carry = (result == 0) ? 1 : 0;
    champion->pc = (champion->pc + offset) % MEM_SIZE;
}

int get_value_and(vm_t *vm, champion_t *champ, int offset, int type)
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

// met a jour l'offset meme si le reg est faux (force a toi enculé)
int and_op(champion_t *champion, vm_t *vm)
{
    int coding_byte = vm->memory[(champion->pc + 1) % MEM_SIZE];
    int offset = 2;
    int types[3] = {0, 0, 0};
    int value1 = 0;
    int value2 = 0;
    int reg_dest = 0;
    int result = 0;

    get_param_types(coding_byte, types);
    value1 = get_value(vm, champion, offset, types[0]);
    update_offset(&offset, types[0], DIR_SIZE);
    value2 = get_value(vm, champion, offset, types[1]);
    update_offset(&offset, types[1], DIR_SIZE);
    result = value1 & value2;
    reg_dest = vm->memory[(champion->pc + offset) % MEM_SIZE];
    offset += 1;
    if (reg_dest < 1 || reg_dest > REG_NUMBER)
        return 0;
    write_and_assign(champion, reg_dest, result, offset);
    return 0;
}
