NAME		= minirt
CFLAGS		= -g 

INCLUDE		= -I./includes 

LIBS		= -lreadline

SRC		= Parsing/main.c \
		Parsing/parse.c\
		Parsing/parse_utils.c\
		Parsing/lexer.c\
		Parsing/parse_rules.c\
		Parsing/helper_func.c\

LIBFT  = libft/ft_atoi.c \
	 	libft/ft_memcpy.c \
		libft/ft_memset.c \
		libft/ft_strchr.c \
		libft/ft_strlen.c \
		libft/ft_isdigit.c \
		libft/ft_strcmp.c \


OBJ		  = $(SRC:.c=.o)
LIBFT_OBJ = $(LIBFT:.c=.o)

all: $(NAME)

$(NAME): $(OBJ) $(LIBFT_OBJ)
	cc $(CFLAGS) $(OBJ) $(LIBFT_OBJ) $(LIBS) -o $(NAME)

%.o: %.c
	cc $(CFLAGS) $(INCLUDE) -c $< -o $@

clean:
	rm -f $(OBJ) $(LIBFT_OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
