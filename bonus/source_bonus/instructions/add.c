/*
** EPITECH PROJECT, 2025
** Corewar instruction
** File description:
** add
*/

#include "bonus.h"

static int check_register(int param1, int param2, int reg_dest)
{
    if (param1 < 1 || param1 > REG_NUMBER || param2 < 1 || param2 > REG_NUMBER
        || reg_dest < 1 || reg_dest > REG_NUMBER) {
        return 1;
    }
    return 0;
}

static int get_result(champion_t *champion, int param1, int param2)
{
    int result = 0;

    param1 = read_int_from_register(champion->registers[param1 - 1]);
    param2 = read_int_from_register(champion->registers[param2 - 1]);
    result = param1 + param2;
    return result;
}

int add(champion_t *champion, vm_t *vm)
{
    int offset = 2;
    int param1 = 0;
    int param2 = 0;
    int reg_dest = 0;
    int result = 0;

    param1 = vm->memory[(champion->pc + offset) % MEM_SIZE];
    offset += 1;
    param2 = vm->memory[(champion->pc + offset) % MEM_SIZE];
    offset += 1;
    reg_dest = vm->memory[(champion->pc + offset) % MEM_SIZE];
    if (check_register(param1, param2, reg_dest)) {
        champion->pc = (champion->pc + offset + 1) % MEM_SIZE;
        return 0;
    }
    result = get_result(champion, param1, param2);
    write_int_to_register(champion->registers[reg_dest - 1], result);
    champion->carry = (result == 0) ? 1 : 0;
    champion->pc = (champion->pc + offset + 1) % MEM_SIZE;
    return 0;
}
