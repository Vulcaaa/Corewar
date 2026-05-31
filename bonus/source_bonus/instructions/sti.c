/*
** EPITECH PROJECT, 2025
** Corewar instruction
** File description:
** sti
*/

#include "bonus.h"

int get_address_sti(vm_t *vm, champion_t *champion, int *offset)
{
    int coding_byte = vm->memory[(champion->pc + 1) % MEM_SIZE];
    int types[3] = {0};
    int val1 = 0;
    int val2 = 0;
    int addr = 0;

    get_param_types(coding_byte, types);
    *offset += 1;
    val1 = get_value(vm, champion, *offset, types[1]);
    update_offset(offset, types[1], IND_SIZE);
    val2 = get_value(vm, champion, *offset, types[2]);
    update_offset(offset, types[2], IND_SIZE);
    addr = (champion->pc + ((val1 + val2) % IDX_MOD));
    if (addr < 0)
        addr += MEM_SIZE;
    addr = addr % MEM_SIZE;
    return addr;
}

int sti(champion_t *champion, vm_t *vm)
{
    int offset = 2;
    int src_reg = vm->memory[(champion->pc + offset) % MEM_SIZE];
    int addr = 0;

    addr = get_address_sti(vm, champion, &offset);
    if (src_reg < 1 || src_reg > REG_NUMBER) {
        champion->pc = (champion->pc + offset) % MEM_SIZE;
        return 0;
    }
    for (int i = 0; i < REG_SIZE; i++) {
        vm->color[(addr + i) % MEM_SIZE] = champion->color;
        vm->memory[(addr + i) % MEM_SIZE] =
            champion->registers[src_reg - 1][i];
    }
    champion->pc = (champion->pc + offset) % MEM_SIZE;
    return 0;
}
