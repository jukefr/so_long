# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: kjullien <kjullien@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/12/05 19:03:01 by kjullien          #+#    #+#              #
#    Updated: 2024/12/05 19:43:32 by kjullien         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME 		:= so_long

FLAGS 		:= -Wall -Wextra -Werror
LIBS 		:= -lmd -lbsd -lXdmcp -lXau -lxcb -lX11 -lXext 

SOURCES 	:= main.c
OBJECTS 	:= $(SOURCES:.c=.o)

MLX_NAME	:= minilibx/libmlx.a
MLX_SOURCES	:= mlx_init.c mlx_new_window.c mlx_pixel_put.c mlx_loop.c \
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
MLX_SOURCES := $(addprefix minilibx/,$(MLX_SOURCES))
MLX_OBJECTS := $(MLX_SOURCES:.c=.o)
MLX_OBJECTS := $(addprefix minilibx/,$(MLX_OBJECTS))

all: $(NAME)

$(MLX_NAME): $(MLX_OBJECTS)
	ar -rcs $^ 

minilibx/%.o: minilibx/%.c minilibx/mlx.h
	cc $(FLAGS) -c $< -o $@

$(NAME): $(OBJECTS) $(MLX_NAME)
	cc $(FLAGS) $^ $(LIBS) -o $(NAME)

%.o: %.c main.h
	cc $(FLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(MLX_OBJECTS)

fclean: clean
	rm -f $(NAME) $(MLX_NAME)

re: fclean all

.PHONY: all clean fclean re

