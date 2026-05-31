/*
** EPITECH PROJECT, 2025
** corewar
** File description:
** init_vm
*/

#include "bonus.h"

vm_t *init_vm(void)
{
    vm_t *vm = malloc(sizeof(vm_t));

    if (!vm)
        return vm;
    for (int i = 0; i < MEM_SIZE; i++) {
        vm->memory[i] = 0;
        vm->color[i] = 0;
    }
    vm->champion = NULL;
    vm->cycle = 0;
    vm->nbr_live = 0;
    vm->cycle_to_die = CYCLE_TO_DIE;
    vm->last_alive = -1;
    return vm;
}
