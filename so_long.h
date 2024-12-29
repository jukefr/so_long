/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kjullien <kjullien@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/05 19:05:31 by kjullien          #+#    #+#             */
/*   Updated: 2024/12/29 16:01:47 by kjullien         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H

# include "libft/libft.h"

# ifndef WINDOW_HEIGHT
#  define WINDOW_HEIGHT 720
# endif
# ifndef WINDOW_WIDTH
#  define WINDOW_WIDTH 1280
# endif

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
	t_texture	exit_open;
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
	int			exit_reachable;
	t_textures	textures;
	t_player	player;
	char		**map;
}				t_game;

// checks_collision.c
void			checks_collision_walls(t_game *game);
void			checks_collision_exit(t_game *game);
void			checks_collision_collectible(t_game *game);

// checks_map_1.c
int				checks_map_5_char(t_game game);
int				checks_map_is_exit(t_game game);
int				checks_map_is_player(t_game game);
int				checks_map_is_collectibles(t_game game);
int				checks_map_is_rectangle(t_game game);

// checks_map_2.c
int				checks_map_is_walled(t_game game);
int				checks_map_is_solvable(t_game game);
int				checks_map_all(t_game game);

// draw.c
void			draw(t_game game);

// utils_draw.c
void			utils_draw_fill_empty(t_game game);
void			utils_draw_exit(t_game game, int i, int j);
void			utils_draw_map(t_game game);
void			utils_draw_player(t_game game);
void			utils_draw_text(t_game game);

// utils_events.c
void			utils_events_cleanup(t_game *game);
void			utils_events_error(char *msg, t_game *game);
int				utils_events_close(t_game *game);
int				utils_events_key(int keycode, t_game *game);

// utils_map_1.c
t_list			**utils_map_parse(int fd, t_list **lst);
void			utils_map_cleanup(char **map, int lines);
char			**utils_map_lst_to_array(t_list *lst, int lines);
void			utils_map_flood_fill(char **map, int x, int y, t_game *game);

// utils_map_2.c
void			utils_map_init_player(t_game *game);
int				utils_map_count_collectibles(t_game game);

// utils_xpm.c
void			utils_xpm_generate_line_1(int fd, char *name);
void			utils_xpm_generate_line_2(int fd, int width, int height);
void			utils_xpm_generate_line_3(int fd, char *color);
void			utils_xpm_generate_line_4(int fd, int width, int height);
void			utils_xpm_generate_line_5(int fd);

// utils.c
char			*utils_strjoin_3(char *one, char *two, char *three);
void			utils_init_checks(int map_fd, char *str, t_game *game);
void			utils_init_textures(t_game *game);
void			utils_init_player(t_game *game);
void			utils_init_game(t_game *game);

// xpm.c
void			xpm_write_check(int fd, char *str, int shouldFree);
void			xpm_single(int cols, int lines, char *color, char *name);
void			xpm_all(t_game game);
void			xpm_load(t_game *game);

#endif // SO_LONG_H
