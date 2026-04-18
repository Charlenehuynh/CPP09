NAME := PmergeMe
CC := c++
FLAGS := -std=c++98 -Wall -Wextra -Werror
SRC := $(wildcard *.cpp)
OBJ := $(SRC:%.cpp=obj/%.o)
all: $(NAME)
obj:
	@mkdir -p obj
obj/%.o: %.cpp | obj
	$(CC) $(FLAGS) -c $< -o $@
$(NAME): $(OBJ)
	$(CC) $(OBJ) $(FLAGS) -o $(NAME)
clean:
	$(RM) -rf obj
fclean: clean
	$(RM) -f $(NAME)
	$(RM) -f main
re: fclean all
.PHONY: all clean fclean re