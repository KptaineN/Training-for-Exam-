NAME     = polyset
CXX      = c++
CXXFLAGS = -Wall -Wextra -Werror -std=c++98

SRCS     = ./array_bag.cpp ./main.cpp ./searchable_array_bag.cpp ./searchable_tree_bag.cpp ./set.cpp ./tree_bag.cpp
OBJS     = $(SRCS:.cpp=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(NAME)

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
