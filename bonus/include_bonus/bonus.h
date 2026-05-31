/*
** EPITECH PROJECT, 2025
** corewar
** File description:
** my.h
*/

#include "op.h"
#include "flag.h"
#include <ncurses.h>
#include <stdarg.h>
#include <stdint.h>
#include <stddef.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

#ifndef MY_H
    #define MY_H

typedef struct champion_s {
    int id;
    header_t *header;
    int load_address;
    uint8_t *code;
    int total_size;
    int cooldown;
    int pc;
    int carry;
    uint8_t registers[REG_NUMBER][REG_SIZE];
    int last_live_cycle;
    bool is_alive;
    int color;
    struct champion_s *next;
} champion_t;

typedef struct vm_s {
    char memory[MEM_SIZE];
    char color[MEM_SIZE];
    champion_t *champion;
    int dump_cycle;
    int cycle;
    int cycle_to_die;
    int nbr_live;
    int last_alive;
} vm_t;

typedef struct op_s {
    char *mnemonique;
    char nbr_args;
    args_type_t type[MAX_ARGS_NUMBER];
    char code;
    int nbr_cycles;
    char *comment;
    int (*function)(champion_t *, vm_t *);
} op_t;

extern const op_t op_tab[];

/* bonus */
void init_ncurses_window(void);
void print_ncurses(vm_t *vm, int scroll_offset);
void exit_ncurses_window(void);
bool have_to_close(void);
int handle_ncurses_input(void);

/*      parser_init     */
int parse_manage(int argc, char **argv, vm_t *vm);
int parse_args(int argc, char **argv,
    parser_config_t *config, champion_config_t champs[]);
void assign_dynamic_values(champion_config_t champs[], int champ_count);
int add_champ_end(vm_t *vm, champion_t *new_champ);
int init_champions(champion_config_t champ[], parser_config_t *config,
    vm_t *vm);
vm_t *init_vm(void);

/*    tools    */
void print_memory(vm_t *vm);
int check_live(vm_t *vm);
char *get_name_by_id(vm_t *vm, int id);
bool is_dump(vm_t *vm);
void update_offset(int *offset, int type, int dir_size);
int read_int_from_register(unsigned char reg[REG_SIZE]);
void write_int_to_register(unsigned char reg[REG_SIZE], int value);
void get_param_types(int coding_byte, int types[3]);
int get_value_signed(vm_t *vm, champion_t *champ, int offset, int type);
int get_value(vm_t *vm, champion_t *champ, int offset, int type);
int to_big_endian_n_bytes(int value, size_t n);
int read_bytes(vm_t *vm, int offset, int size);
void write_bytes(uint8_t *dest, int value, int size);
int read_signed_bytes(vm_t *vm, int offset, int size);
int reverse_bytes(int value);
int free_vm(vm_t *vm);

/*      lib     */
int my_atoi(const char *str);
int mini_printf(const char *format, ...);
int mini_printstderr(const char *format, ...);
int my_strlen(char const *str);
int my_strcmp(char const *s1, char const *s2);

/*     Corewar     */
void load_child(champion_t *child, vm_t *vm);
int load_robots(vm_t *vm);
int corewar(vm_t *vm);

/* op */
int live(champion_t *champion, vm_t *vm);
int ld_op(champion_t *champion, vm_t *vm);
int st_op(champion_t *champion, vm_t *vm);
int add(champion_t *champion, vm_t *vm);
int sub(champion_t *champion, vm_t *vm);
int and_op(champion_t *champion, vm_t *vm);
int or_op(champion_t *champion, vm_t *vm);
int xor_op(champion_t *champion, vm_t *vm);
int zjmp(champion_t *champion, vm_t *vm);
int ldi(champion_t *champion, vm_t *vm);
int sti(champion_t *champion, vm_t *vm);
int fork_op(champion_t *champion, vm_t *vm);
int lld(champion_t *champion, vm_t *vm);
int lldi(champion_t *champion, vm_t *vm);
int lfork(champion_t *champion, vm_t *vm);
int aff(champion_t *champion, vm_t *vm);

#endif /* !MY_H */
