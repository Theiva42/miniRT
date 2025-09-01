NAME		= minirt
CFLAGS		= -g 

INCLUDE		= -I./includes 

LIBS		= -lreadline

SRC		= Parsing/main.c \
		Parsing/parse.c\
		Parsing/parse_utils.c\
		Parsing/camera.c \
		Parsing/lexer.c\
		Parsing/parse_rules.c\
				

OBJ		= $(SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	cc $(CFLAGS) $(OBJ) $(LIBS) -o $(NAME)

%.o: %.c
	cc $(CFLAGS) $(INCLUDE) -c $< -o $@

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
