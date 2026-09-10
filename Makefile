# Copyright (c) 2026 gchinaul Author. All Rights Reserved.

NAME = ft_malcolm

CC = gcc
CFLAGS = -Wall -Werror -Wextra

SRCS = \
			 main.c \
			 utils/mac_copy.c \
			 utils/mac_print.c \
			 parse/resolve_ip.c \
			 parse/resolve_mac.c \
			 parse/parse_args.c \
			 iface/get_iface.c \
			 arp/arp_build.c \
			 arp/arp_send.c \
			 arp/arp_wait_request.c

OBJS = $(SRCS:.c=.o)

.PHONY: all
all : $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) -o $(NAME) $(OBJS)

.PHONY: clean
clean:
	rm -f $(OBJS)

.PHONY: fclean
fclean: clean
	rm -f $(NAME)

.PHONY: re
re: fclean all
