/*
** EPITECH PROJECT, 2024
** string to int
** File description:
** convert a string into a int
*/

#include "bonus.h"

int my_atoi(const char *str)
{
    int result = 0;
    int i = 0;

    if (str == NULL || str[0] == '\0') {
        return 84;
    }
    while (str[i] != '\0') {
        if (str[i] < '0' || str[i] > '9') {
            return 84;
        }
        result = result * 10 + (str[i] - '0');
        i++;
    }
    return result;
}
