/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kjullien <kjullien@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/05 19:05:31 by kjullien          #+#    #+#             */
/*   Updated: 2024/12/19 15:26:50 by kjullien         ###   ########.fr       */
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

void			xpm_write_check(int fd, char *str, int shouldFree);
void			xpm_generate(int cols, int lines, char *color, char *name);
void			xpm_generate_all(t_game game);

void			xpm_write_line1(int fd, char *name);
void			xpm_write_line2(int fd, int width, int height);
void			xpm_write_line3(int fd, char *color);
void			xpm_write_line4(int fd, int width, int height);
void			xpm_write_line5(int fd);

void			handle_error(char *msg, t_game *game);
void			cleanup(t_game *game);
char			*ft_strjoin3(char *one, char *two, char *three);
int				successful_close(t_game *game);

void			draw_player(t_game game);
void			draw_map(t_game game);
void			draw_fill_empty(t_game game);
void			draw_moves(t_game game);
void			draw_exit(t_game game, int i, int j);

void			draw(t_game game);

void			check_collision(t_game *game);
void			check_exit(t_game *game);
void			check_collectible(t_game *game);

t_list			**parse_map_file(int fd, t_list **lst);
void			free_map_array(char **map, int lines);
char			**lst_to_array(t_list *lst, int lines);
void			flood_fill(char **map, int x, int y, t_game *game);

int				map_checks_is_5_characters(t_game game);
int				map_checks_is_exit(t_game game);
int				map_checks_is_player(t_game game);
int				map_checks_is_collectibles(t_game game);
int				map_checks_is_rectangle(t_game game);

int				map_checks_is_walled(t_game game);
int				map_checks_is_solvable(t_game game);
int				map_checks_validate_map(t_game game);

#endif // SO_LONG_H
