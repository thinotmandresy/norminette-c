NAME   = norminette-c
CC     = cc
CFLAGS = -Wall -Werror -Wextra -I include

SRCS = \
	src/main.c \
	src/source.c \
	src/report/report.c \
	src/report/report_print.c \
	src/rules/registry.c \
	src/rules/header_check.c \
	src/rules/header_rule.c \
	src/rules/line_empty.c \
	src/rules/line_len.c \
	src/rules/line_ws.c \
	src/utils/file.c \
	src/utils/vec.c \
	src/utils/strbuf.c

OBJS = $(SRCS:src/%.c=obj/%.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

obj/%.o: src/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf obj

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
