# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: kjullien <kjullien@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/12/05 19:03:01 by kjullien          #+#    #+#              #
#    Updated: 2024/12/29 07:31:14 by kjullien         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME 				:= so_long

FLAGS 				:= -Wall -Wextra -Werror -g3
LIBS 				:= -lmd -lbsd -lXdmcp -lXau -lxcb -lX11 -lXext -lm

SOURCES 			:= checks_collision.c checks_map_1.c checks_map_2.c draw.c \
	so_long.c utils_draw.c utils_events.c utils_map_1.c utils_map_2.c \
	utils_xpm.c utils.c xpm.c
OBJECTS 			:= $(SOURCES:.c=.o)

MLX_NAME			:= minilibx/libmlx.a
MLX_SOURCES			:= mlx_init.c mlx_new_window.c mlx_pixel_put.c mlx_loop.c \
	mlx_mouse_hook.c mlx_key_hook.c mlx_expose_hook.c mlx_loop_hook.c \
	mlx_int_anti_resize_win.c mlx_int_do_nothing.c \
	mlx_int_wait_first_expose.c mlx_int_get_visual.c \
	mlx_flush_event.c mlx_string_put.c mlx_set_font.c \
	mlx_new_image.c mlx_get_data_addr.c \
	mlx_put_image_to_window.c mlx_get_color_value.c mlx_clear_window.c \
	mlx_xpm.c mlx_int_str_to_wordtab.c mlx_destroy_window.c \
	mlx_int_param_event.c mlx_int_set_win_event_mask.c mlx_hook.c \
	mlx_rgb.c mlx_destroy_image.c mlx_mouse.c mlx_screen_size.c \
	mlx_destroy_display.c
MLX_SOURCES 		:= $(addprefix minilibx/,$(MLX_SOURCES))
MLX_OBJECTS 		:= $(MLX_SOURCES:.c=.o)

LIBFT_NAME 			:= libft/libft.a
LIBFT_SOURCES 		:= ft_isalpha.c ft_isdigit.c ft_isalnum.c \
	ft_isascii.c ft_isprint.c ft_strlen.c ft_memset.c \
	ft_bzero.c ft_memcpy.c ft_memmove.c ft_strlcpy.c \
	ft_strlcat.c ft_toupper.c ft_tolower.c ft_strchr.c \
	ft_strrchr.c ft_strncmp.c ft_memchr.c ft_memcmp.c \
	ft_strnstr.c ft_atoi.c ft_calloc.c ft_strdup.c \
	ft_substr.c ft_strjoin.c ft_strtrim.c ft_split.c \
	ft_itoa.c ft_strmapi.c ft_striteri.c ft_putchar_fd.c \
	ft_putstr_fd.c ft_putendl_fd.c ft_putnbr_fd.c ft_lstnew_bonus.c \
	ft_lstadd_front_bonus.c ft_lstsize_bonus.c ft_lstlast_bonus.c \
	ft_lstadd_back_bonus.c ft_lstdelone_bonus.c ft_lstclear_bonus.c \
	ft_lstiter_bonus.c ft_lstmap_bonus.c \
	ft_printf.c ft_printf_hexadecimal.c	ft_printf_integer.c \
	ft_printf_unsigned_integer.c get_next_line.c 
LIBFT_SOURCES 		:= $(addprefix libft/,$(LIBFT_SOURCES))
LIBFT_OBJECTS 		:= $(LIBFT_SOURCES:.c=.o)


all: $(NAME)

$(MLX_NAME): $(MLX_OBJECTS)
	ar -rcs $@ $^ 

minilibx/%.o: minilibx/%.c minilibx/mlx.h
	cc -I/usr/include -c $< -o $@

$(LIBFT_NAME): $(LIBFT_OBJECTS)
	ar -rcs $@ $^ 

libft/%.o: libft/%.c libft/libft.h
	cc $(FLAGS) -c $< -o $@


$(NAME): $(OBJECTS) $(MLX_NAME) $(LIBFT_NAME)
	cc $(FLAGS) $^ $(LIBS) -o $(NAME)

%.o: %.c so_long.h
	cc $(FLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(MLX_OBJECTS) $(LIBFT_OBJECTS)

fclean: clean
	rm -f $(NAME) $(MLX_NAME) $(LIBFT_NAME)

re: fclean all

.PHONY: all clean fclean re

