/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kjullien <kjullien@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/05 18:52:39 by kjullien          #+#    #+#             */
/*   Updated: 2024/12/19 12:49:43 by kjullien         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft/libft.h"
#include "minilibx/mlx.h"
#include "so_long.h"
#include <fcntl.h>
#include <stddef.h>
#include <stdlib.h>
#include <unistd.h>

void	successful_close(t_game *game)
{
	cleanup(game);
	exit(EXIT_SUCCESS);
}

void	init_player(t_game *game)
{
	int	i;
	int	j;

	i = 0;
	while (i < game->lines)
	{
		j = 0;
		while (j < game->columns)
		{
			if (game->map[i][j] == 'P')
			{
				game->player.x = j;
				game->player.y = i;
				game->player.x_prev = j;
				game->player.y_prev = i;
				game->player.moves = 0;
			}
			j++;
		}
		i++;
	}
}

int	key_event(int keycode, t_game *game)
{
	game->player.x_prev = game->player.x;
	game->player.y_prev = game->player.y;
	if (keycode == 97 && game->player.x > 0)
		game->player.x--;
	else if (keycode == 100 && game->player.x < game->columns - 1)
		game->player.x++;
	else if (keycode == 119 && game->player.y > 0)
		game->player.y--;
	else if (keycode == 115 && game->player.y < game->lines - 1)
		game->player.y++;
	else if (keycode == 65307)
		successful_close(game);
	if (keycode == 97 || keycode == 100 || keycode == 119 || keycode == 115)
	{
		check_collision(game);
		check_collectible(game);
		check_exit(game);
		draw(*game);
	}
	return (0);
}

void	textures_load(t_game *game)
{
	game->textures.wall.image = mlx_xpm_file_to_image(game->mlx,
			"textures/wall.xpm", &game->textures.wall.width,
			&game->textures.wall.height);
	game->textures.collectible.image = mlx_xpm_file_to_image(game->mlx,
			"textures/collectible.xpm", &game->textures.collectible.width,
			&game->textures.collectible.height);
	game->textures.exit.image = mlx_xpm_file_to_image(game->mlx,
			"textures/exit.xpm", &game->textures.exit.width,
			&game->textures.exit.height);
	game->textures.exit_open.image = mlx_xpm_file_to_image(game->mlx,
			"textures/exit-open.xpm", &game->textures.exit_open.width,
			&game->textures.exit_open.height);
	game->textures.player.image = mlx_xpm_file_to_image(game->mlx,
			"textures/player.xpm", &game->textures.player.width,
			&game->textures.player.height);
	game->textures.empty.image = mlx_xpm_file_to_image(game->mlx,
			"textures/empty.xpm", &game->textures.empty.width,
			&game->textures.empty.height);
}

int	count_collectibles(t_game game)
{
	int	i;
	int	j;
	int	count;

	i = 0;
	count = 0;
	while (i < game.lines)
	{
		j = 0;
		while (j < game.columns)
		{
			if (game.map[i][j] == 'C')
			{
				count++;
			}
			j++;
		}
		i++;
	}
	return (count);
}

int	main(int argc, char *argv[])
{
	t_game	game;
	int		map_fd;
	char	*end_arg;
	int		i;
	int		j;
	t_list	*temp_lst;

	game.mlx = mlx_init();
	if (argc != 2)
		handle_error("Usage: ./so_long <.ber_map_path>", NULL);
	end_arg = ft_substr(argv[1], ft_strlen(argv[1]) - 4, ft_strlen(argv[1])
			- 1);
	if (ft_strncmp(".ber", end_arg, 4))
		handle_error("Map path does not end in .ber...", NULL);
	free(end_arg);
	map_fd = open(argv[1], O_RDONLY);
	if (map_fd == -1)
		handle_error("Cannot read map file...", NULL);
	temp_lst = NULL;
	if (!parse_map_file(map_fd, &temp_lst))
		handle_error("Failed to parse map file...", NULL);
	game.lines = ft_lstsize(temp_lst);
	game.columns = ft_strlen(temp_lst->content);
	game.map = lst_to_array(temp_lst, game.lines);
	ft_lstclear(&temp_lst, free);
	if (!game.map)
		handle_error("Failed to convert map to array...", &game);
	game.collectibles = count_collectibles(game);
	if (!map_checks_validate_map(game))
	{
		cleanup(&game);
		return (EXIT_FAILURE);
	}
	init_player(&game);
	if (!map_checks_is_solvable(game))
		handle_error("Map must be solvable...", &game);
	game.mlx_win = mlx_new_window(game.mlx, WINDOW_WIDTH / game.columns
			* game.columns, WINDOW_HEIGHT / game.lines * game.lines, "so_long");
	xpm_generate(game.columns, game.lines, "#0C315B", "wall");
	xpm_generate(game.columns, game.lines, "#C2CBD6", "collectible");
	xpm_generate(game.columns, game.lines, "#C663C0", "exit");
	xpm_generate(game.columns, game.lines, "#39A6C9", "exit-open");
	xpm_generate(game.columns, game.lines, "#68A1DC", "player");
	xpm_generate(game.columns, game.lines, "#5C67AB", "empty");
	textures_load(&game);
	draw(game);
	mlx_hook(game.mlx_win, 17, 0L, &successful_close, &game);
	mlx_key_hook(game.mlx_win, key_event, &game);
	mlx_loop(game.mlx);
	cleanup(&game);
	return (EXIT_SUCCESS);
}
