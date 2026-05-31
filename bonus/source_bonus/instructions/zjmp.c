/*
** EPITECH PROJECT, 2025
** Corewar instruction
** File description:
** zjmp
*/

#include "bonus.h"

int zjmp(champion_t *champion, vm_t *vm)
{
    int offset = 1;
    int value1 = read_signed_bytes(vm,
        (champion->pc + offset) % MEM_SIZE, IND_SIZE);

    if (champion->carry == 1) {
        champion->pc = (champion->pc + (value1 % IDX_MOD)) % MEM_SIZE;
    } else {
        offset += IND_SIZE;
        champion->pc = (champion->pc + offset) % MEM_SIZE;
    }
    return 0;
}
