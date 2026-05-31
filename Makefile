##
## EPITECH PROJECT, 2024
## Makefile
## File description:
## Makefile
##

SRC	=	$(shell find -name "*.c" -not -path "./bonus/*")
SRC_BONUS	=	$(shell find bonus -name "*.c")

OBJ	=	$(SRC:.c=.o)
OBJ_BONUS	=	$(SRC_BONUS:.c=.o)

CFLAGS    =    -W -Wall -Wextra -Werror
CPPFLAGS    =    -I include/
CPPFLAGS_BONUS = -I bonus/include_bonus

NAME    =    corewar
NAME_BONUS    =    corewar_bonus

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(OBJ) -o $(NAME)

clean:
	$(RM) $(OBJ)

fclean: clean
	$(RM) $(NAME)

re: fclean all

bonus: CPPFLAGS=$(CPPFLAGS_BONUS)
bonus: $(OBJ_BONUS)
	$(CC) $(OBJ_BONUS) -o $(NAME_BONUS) -lncurses

bonus_clean:
	$(RM) $(OBJ_BONUS)

bonus_fclean: bonus_clean
	$(RM) $(NAME_BONUS)

bonus_re: bonus_fclean bonus
