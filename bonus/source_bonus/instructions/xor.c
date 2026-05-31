/*
** EPITECH PROJECT, 2025
** Corewar instruction
** File description:
** xor
*/

#include "bonus.h"

static void write_and_assign(
    champion_t *champion, int reg_dest, int result, int offset)
{
    write_int_to_register(champion->registers[reg_dest - 1], result);
    champion->carry = (result == 0) ? 1 : 0;
    champion->pc = (champion->pc + offset) % MEM_SIZE;
}

int xor_op(champion_t *champion, vm_t *vm)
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
    update_offset(&offset, types[0], IND_SIZE);
    value2 = get_value(vm, champion, offset, types[1]);
    update_offset(&offset, types[1], IND_SIZE);
    result = value1 ^ value2;
    reg_dest = vm->memory[(champion->pc + offset) % MEM_SIZE];
    offset += 1;
    if (reg_dest < 1 || reg_dest > REG_NUMBER)
        return 0;
    write_and_assign(champion, reg_dest, result, offset);
    return 0;
}
