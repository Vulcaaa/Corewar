/*
** EPITECH PROJECT, 2025
** corewar
** File description:
** dfg
*/

#include "bonus.h"

// en Big Endian
int read_int_from_register(unsigned char reg[REG_SIZE])
{
    int value = 0;

    for (int i = 0; i < REG_SIZE; i++) {
        value = (value << 8) | reg[i];
    }
    return value;
}

void write_int_to_register(unsigned char reg[REG_SIZE], int value)
{
    for (int i = REG_SIZE - 1; i >= 0; i--) {
        reg[i] = value & 0xFF;
        value >>= 8;
    }
}
