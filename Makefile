NAME = rush02

CC = cc
CFLAGS = -Wall -Wextra -Werror

SRCS = main.c \
		read_file.c \
		parse_dict.c \
		parse_line.c \
		parse_number.c \
		convert_number.c \
		convert_group.c \
		convert_str.c \
		dict_list.c \
		free_dict.c \
		utils_char.c \
		utils_str.c \
		error.c

OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re