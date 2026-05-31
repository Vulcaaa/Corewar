/*
** EPITECH PROJECT, 2025
** Corewwar
** File description:
** load robots in the memory
*/

#include "my.h"

int load_robots(vm_t *vm)
{
    champion_t *champ = vm->champion;

    while (champ) {
        for (int i = 0; i < champ->total_size; i++) {
            vm->memory[champ->load_address + i] = champ->code[i];
        }
        champ = champ->next;
    }
    return 0;
}
