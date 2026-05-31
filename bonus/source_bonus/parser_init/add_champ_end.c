/*
** EPITECH PROJECT, 2025
** corewar
** File description:
** add champ end
*/

#include "bonus.h"

int add_champ_end(vm_t *vm, champion_t *new_champ)
{
    champion_t *tmp = vm->champion;

    if (!tmp) {
        vm->champion = new_champ;
        return 0;
    }
    for (; tmp->next; tmp = tmp->next);
    tmp->next = new_champ;
    return 0;
}
