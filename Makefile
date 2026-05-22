# Library name
NAME = get_next_line.a

# Compiler and flags
CC = cc
CFLAGS = -Wall -Wextra -Werror
AR = ar
ARFLAGS = rcs

#BUFFER_SIZE default
BUFFER_SIZE = 10

# Root files
SRCS = get_next_line.c  get_next_line_utils.c /

# Object files
OBJS = $(SRCS:.c=.o)

# Rules / Targets
all: $(NAME)

# Makes library
$(NAME): $(OBJS)
	$(AR) $(ARFLAGS) $(NAME) $(OBJS)

# Compile .c a .o
%.o: %.c
	$(CC) $(CFLAGS) -D BUFFER_SIZE=$(BUFFER_SIZE) -c $< -o $@

# Clean objects
clean:
	rm -f $(OBJS)

# Clean all
fclean: clean
	rm -f $(NAME)

# Re- Compile
re: fclean all

# Avoid conflicts with files with same name
.PHONY: all clean fclean re