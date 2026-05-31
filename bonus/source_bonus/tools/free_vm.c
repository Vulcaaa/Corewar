/*
** EPITECH PROJECT, 2025
** corewar
** File description:
** free_vm
*/

#include "bonus.h"

int free_champ(champion_t *champ)
{
    champion_t *prev = NULL;
    champion_t *tmp = champ;

    while (tmp->next) {
        prev = tmp;
        tmp = tmp->next;
        if (prev->header)
            free(prev->header);
        if (prev->code)
            free(prev->code);
        free(prev);
    }
    return 0;
}

int free_vm(vm_t *vm)
{
    free_champ(vm->champion);
    free(vm);
    return 0;
}
