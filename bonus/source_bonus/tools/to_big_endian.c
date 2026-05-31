/*
** EPITECH PROJECT, 2025
** corewar
** File description:
** reverse bytes
*/

#include "bonus.h"
#include "op.h"

int reverse_bytes(int value)
{
    return ((value & 0xFF000000) >> 24) |
    ((value & 0x00FF0000) >> 8) |
    ((value & 0x0000FF00) << 8) |
    ((value & 0x000000FF) << 24);
}

int to_big_endian_n_bytes(int value, size_t n)
{
    uint8_t *byte_ptr = (uint8_t *)&value;
    uint8_t temp;

    for (size_t i = 0; i < n / 2; i++) {
        temp = byte_ptr[i];
        byte_ptr[i] = byte_ptr[n - 1 - i];
        byte_ptr[n - 1 - i] = temp;
    }
    return value;
}
