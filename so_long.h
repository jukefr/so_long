/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kjullien <kjullien@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/05 19:05:31 by kjullien          #+#    #+#             */
/*   Updated: 2024/12/11 01:55:21 by kjullien         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H

# include "libft/libft.h"

# define WINDOW_HEIGHT 720
# define WINDOW_WIDTH 1280

typedef struct s_texture
{
	void		*image;
	int			width;
	int			height;
}				t_texture;

typedef struct s_textures
{
	t_texture	wall;
	t_texture	collectible;
	t_texture	exit;
	t_texture	player;
	t_texture	empty;
}				t_textures;

typedef struct s_player
{
	int			x;
	int			y;
	int			x_prev;
	int			y_prev;
	int			moves;
}				t_player;

typedef struct s_game
{
	void		*mlx;
	void		*mlx_win;
	int			lines;
	int			columns;
	int			collectibles;
	t_textures	textures;
	t_player	player;
	t_list		*map_lst;
}				t_game;

// xpm_generate.c
void			xpm_generate(int cols, int lines, char *color, char *name);

// xpm_generate_lines.c
void			xpm_write_line1(int fd, char *name);
void			xpm_write_line2(int fd, int width, int height);
void			xpm_write_line3(int fd, char *color);
void			xpm_write_line4(int fd, int width, int height);
void			xpm_write_line5(int fd);

// xpm_generate_utils.c
void			xpm_write_check(int fd, char *str, int shouldFree);

// ft_strjoin_utils.c
char			*ft_strjoin3(char *one, char *two, char *three);

// error_utils.c
void			handle_error(char *msg);

// draw.c
void			draw(t_game game);
void			draw_player(t_game game);
void			draw_map(t_game game);
void			draw_fill_empty(t_game game);

// checks.c
void			check_collision(t_game *game);
void			check_exit(t_game *game);
void			check_collectible(t_game *game);

#endif // SO_LONG_H
