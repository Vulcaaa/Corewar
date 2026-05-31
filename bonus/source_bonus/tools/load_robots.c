/*
** EPITECH PROJECT, 2025
** Corewwar
** File description:
** load robots in the memory
*/

#include "bonus.h"

void load_child(champion_t *child, vm_t *vm)
{
    int load_address = child->load_address;

    if (load_address < 0)
        load_address += MEM_SIZE;
    load_address = load_address % MEM_SIZE;
    for (int i = 0; i < child->total_size; i++) {
        vm->color[load_address + i] = child->color;
        vm->memory[load_address + i] = child->code[i];
    }
}

int load_robots(vm_t *vm)
{
    champion_t *champ = vm->champion;
    int count = 1;

    while (champ) {
        champ->color = count;
        for (int i = 0; i < champ->total_size; i++) {
            vm->memory[champ->load_address + i] = champ->code[i];
            vm->color[champ->load_address + i] = champ->color;
        }
        count++;
        champ = champ->next;
    }
    return 0;
}
