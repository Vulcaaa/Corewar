/*
** EPITECH PROJECT, 2025
** Corewar
** File description:
** dump the memory if needed
*/

#include "bonus.h"

void print_hex_byte(int value)
{
    char hex_digits[] = "0123456789ABCDEF";
    uint8_t byte = (uint8_t)value;

    mini_printf("%c%c", hex_digits[(byte >> 4) & 0xF], hex_digits[byte & 0xF]);
}

void print_memory(vm_t *vm)
{
    for (int i = 0; i < MEM_SIZE; i++) {
        if (i % 32 == 0 && i != 0)
            mini_printf("\n");
        print_hex_byte(vm->memory[i]);
        mini_printf(" ");
    }
    mini_printf("\n");
    return;
}

bool is_dump(vm_t *vm)
{
    if (vm->dump_cycle == -1)
        return false;
    if (vm->cycle == vm->dump_cycle) {
        print_memory(vm);
        return true;
    }
    return false;
}
