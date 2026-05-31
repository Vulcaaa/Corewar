/*
** EPITECH PROJECT, 2025
** corewar
** File description:
** header file for the flag parsing
*/

#include "op.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>
#include <stdbool.h>

#ifndef FLAG_H
    #define FLAG_H
    #define MAX_CHAMPIONS 4

typedef struct parser_config_s {
    int status;
    int champ_count; //
    int dump_cycle; // -1 if not specified
} parser_config_t;

typedef struct champion_config_s {
    int prog_number;    // -1 if dynamic
    int load_address;   // -1 if dynamic
    char *prog_name;
} champion_config_t;

typedef struct flag_context_s {
    parser_config_t *config;
    champion_config_t *champ;
} flag_context_t;

typedef struct flag_parser_s {
    const char *flag;
    int (*handler)(int *i, int argc, char **argv, flag_context_t *ctx);
} flag_parser_t;

int handle_dump(int *index, int argc, char **argv, flag_context_t *ctx);
int handle_prog_number(int *index, int argc, char **argv, flag_context_t *ctx);
int handle_load_address(int *index, int argc,
    char **argv, flag_context_t *ctx);

#endif /*!FLAG_H*/
