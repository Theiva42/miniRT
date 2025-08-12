NAME		= minirt
CFLAGS		= -g 

LIBFT_DIR	= 

INCLUDE		= -I./includes 

LIBS		= -lreadline \
			  -L$(LIBFT_DIR) -lft \

SRC			= Parsing/main.c \
			Parsing/parsing.c\
			Parsing/camera.c \
			Parsing/lexer.c\
				

OBJ			= $(SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	#$(MAKE) -C $(LIBFT_DIR)  CFLAGS="$(CFLAGS)"
	#$(MAKE) -C $(LIBFT_DIR) bonus CFLAGS="$(CFLAGS)"
	cc $(CFLAGS) $(OBJ) $(LIBS) -o $(NAME)

%.o: %.c
	cc $(CFLAGS) $(INCLUDE) -c $< -o $@

clean:
	$(MAKE) -C $(LIBFT_DIR) clean
	rm -f $(OBJ)

fclean: clean
	$(MAKE) -C $(LIBFT_DIR) fclean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
