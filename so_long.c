/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kjullien <kjullien@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/05 18:52:39 by kjullien          #+#    #+#             */
/*   Updated: 2024/12/10 23:55:19 by kjullien         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft/libft.h"
#include "minilibx/mlx.h"
#include "so_long.h"
#include <fcntl.h>
#include <stddef.h>
#include <stdlib.h>
#include <unistd.h>

t_list	**parse_map_file(int fd, t_list **lst)
{
	char	*line;
	t_list	*new;
	char	*tmp;

	line = get_next_line(fd);
	tmp = line;
	line = ft_strtrim(line, "\n");
	free(tmp);
	while (line)
	{
		ft_printf("%s", line);
		if (!line)
			return (lst);
		new = ft_lstnew(line);
		if (!new)
		{
			ft_lstclear(lst, free);
			return (NULL);
		}
		ft_lstadd_back(lst, new);
		line = get_next_line(fd);
	}
	close(fd);
	return (lst);
}

void	init_player(t_player *player, t_list *map_lst, int lines, int columns)
{
	int	i;
	int	j;

	i = 0;
	while (i < lines)
	{
		j = 0;
		while (j < columns)
		{
			if (((char *)map_lst->content)[j] == 'P')
			{
				player->x = j;
				player->y = i;
			}
			j++;
		}
		map_lst = map_lst->next;
		i++;
	}
}

void	draw_fill_empty(t_game game, t_list *map_lst, t_textures textures,
		int lines, int columns)
{
	int	i;
	int	j;

	i = 0;
	while (i < lines)
	{
		j = 0;
		while (j < columns)
		{
			mlx_put_image_to_window(game.mlx, game.mlx_win,
				textures.empty.image, j * textures.empty.width, i
				* textures.empty.height);
			j++;
		}
		map_lst = map_lst->next;
		i++;
	}
}

void	draw_map(t_game game, t_list *map_lst, t_textures textures, int lines,
		int columns)
{
	int	i;
	int	j;

	i = 0;
	while (i < lines)
	{
		j = 0;
		while (j < columns)
		{
			if (((char *)map_lst->content)[j] == '1')
				mlx_put_image_to_window(game.mlx, game.mlx_win,
					textures.wall.image, j * textures.wall.width, i
					* textures.wall.height);
			// else if (((char *)map_lst->content)[j] == '0')
			// 	mlx_put_image_to_window(game.mlx, game.mlx_win,
			// 		textures.empty.image, j * textures.empty.width, i
			// 		* textures.empty.height);
			else if (((char *)map_lst->content)[j] == 'C')
				mlx_put_image_to_window(game.mlx, game.mlx_win,
					textures.collectible.image, j * textures.collectible.width,
					i * textures.collectible.height);
			else if (((char *)map_lst->content)[j] == 'E')
				mlx_put_image_to_window(game.mlx, game.mlx_win,
					textures.exit.image, j * textures.exit.width, i
					* textures.exit.height);
			// else if (((char *)map_lst->content)[j] == 'P')
			// 	mlx_put_image_to_window(game.mlx, game.mlx_win,
			// 		textures.player.image, j * textures.player.width, i
			// 		* textures.player.height);
			j++;
		}
		map_lst = map_lst->next;
		i++;
	}
}

void	draw_player(t_game game, t_player player, t_textures textures)
{
	mlx_put_image_to_window(game.mlx, game.mlx_win, textures.player.image,
		player.x * textures.player.width, player.y * textures.player.height);
}

void	draw(t_game game)
{
	draw_fill_empty(game, game.map_lst, game.textures, game.lines,
		game.columns);
	draw_map(game, game.map_lst, game.textures, game.lines, game.columns);
	draw_player(game, game.player, game.textures);
}

int	key_event(int keycode, t_game *game)
{
	ft_printf("key: %i\n", keycode);
	if (keycode == 97)
		game->player.x--;
	else if (keycode == 100)
		game->player.x++;
	else if (keycode == 119)
		game->player.y--;
	else if (keycode == 115)
		game->player.y++;
	else if (keycode == 65307)
		exit(EXIT_SUCCESS);
	draw(*game);
	return (0);
}

int	main(int argc, char *argv[])
{
	t_game	game;
	int		map_fd;
	char	*end_arg;
	int		i;
	int		j;

	game.mlx = mlx_init();
	if (argc != 2)
		handle_error("Usage: ./so_long <.ber_map_path>");
	end_arg = ft_substr(argv[1], ft_strlen(argv[1]) - 4, ft_strlen(argv[1])
			- 1);
	if (ft_strncmp(".ber", end_arg, 4))
		handle_error("Map path does not end in .ber...");
	map_fd = open(argv[1], O_RDONLY);
	if (map_fd == -1)
		handle_error("Cannot read map file...");
	game.map_lst = NULL;
	if (!parse_map_file(map_fd, &game.map_lst))
		handle_error("Failed to parse map file to list...");
	game.lines = ft_lstsize(game.map_lst);
	game.columns = ft_strlen(game.map_lst->content);
	init_player(&game.player, game.map_lst, game.lines, game.columns);
	ft_printf("lines: %i\n", game.lines);
	ft_printf("columns: %i\n", game.columns);
	game.mlx_win = mlx_new_window(game.mlx, WINDOW_WIDTH / game.columns
			* game.columns, WINDOW_HEIGHT / game.lines * game.lines, "so_long");
	// generate textures
	xpm_generate(game.columns, game.lines, "red", "wall");
	xpm_generate(game.columns, game.lines, "yellow", "collectible");
	xpm_generate(game.columns, game.lines, "green", "exit");
	xpm_generate(game.columns, game.lines, "blue", "player");
	xpm_generate(game.columns, game.lines, "gray", "empty");
	// load textures
	game.textures.wall.image = mlx_xpm_file_to_image(game.mlx,
			"textures/wall.xpm", &game.textures.wall.width,
			&game.textures.wall.height);
	game.textures.collectible.image = mlx_xpm_file_to_image(game.mlx,
			"textures/collectible.xpm", &game.textures.collectible.width,
			&game.textures.collectible.height);
	game.textures.exit.image = mlx_xpm_file_to_image(game.mlx,
			"textures/exit.xpm", &game.textures.exit.width,
			&game.textures.exit.height);
	game.textures.player.image = mlx_xpm_file_to_image(game.mlx,
			"textures/player.xpm", &game.textures.player.width,
			&game.textures.player.height);
	game.textures.empty.image = mlx_xpm_file_to_image(game.mlx,
			"textures/empty.xpm", &game.textures.empty.width,
			&game.textures.empty.height);
	mlx_key_hook(game.mlx_win, key_event, &game);
	mlx_loop(game.mlx);
	return (EXIT_SUCCESS);
}
