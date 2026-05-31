/*
** EPITECH PROJECT, 2025
** corewar
** File description:
** main
*/

#include "my.h"

// changer tous ceux qui peuvent prendre un reg ->
//si reg est faux mettre a jour l'offset quand meme. (faut vrm faire ca ??)
int main(int argc, char **argv)
{
    vm_t *vm = init_vm();

    if (!vm)
        return 84;
    if (parse_manage(argc, argv, vm) == 84) {
        free_vm(vm);
        return 84;
    }
    load_robots(vm);
    corewar(vm);
    free_vm(vm);
    return 0;
}
