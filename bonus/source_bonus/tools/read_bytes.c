/*
** EPITECH PROJECT, 2025
** dfg
** File description:
** sdfgh
*/

#include "bonus.h"

void write_bytes(uint8_t *dest, int value, int size)
{
    for (int i = 0; i < size; i++) {
        dest[size - 1 - i] = (value >> (i * 8)) & 0xFF;
    }
}

// lecture en Big Endian
int read_bytes(vm_t *vm, int offset, int size)
{
    int value = 0;
    uint8_t byte;

    for (int i = 0; i < size; i++) {
        value <<= 8;
        byte = vm->memory[(offset + i) % MEM_SIZE];
        value |= byte;
    }
    return value;
}

int read_signed_bytes(vm_t *vm, int offset, int size)
{
    int value = read_bytes(vm, offset, size);

    if (size == 2 && (value & 0x8000))
        return value - 0x10000;
    else if (size == 4 && (value & 0x80000000))
        return value - 0x100000000;
    return value;
}
