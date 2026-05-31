/*
** EPITECH PROJECT, 2025
** Corewar instruction
** File description:
** live
*/

#include "my.h"

// int id = read_bytes(vm, champion->pc + 1 % MEM_SIZE, DIR_SIZE);
int live(champion_t *champion, vm_t *vm)
{
    mini_printf("The player %d(%s) is alive.\n", champion->id,
        champion->header->prog_name);
    champion->last_live_cycle = vm->cycle;
    champion->carry = 1;
    champion->is_alive = true;
    vm->nbr_live += 1;
    vm->last_alive = champion->id;
    champion->pc = (champion->pc + 5) % MEM_SIZE;
    return 0;
}
