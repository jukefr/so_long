/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_events.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kjullien <kjullien@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/11 03:37:23 by kjullien          #+#    #+#             */
/*   Updated: 2024/12/19 18:24:30 by kjullien         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft/libft.h"
#include "minilibx/mlx.h"
#include "so_long.h"
#include <stdio.h>
#include <stdlib.h>

void	utils_events_cleanup(t_game *game)
{
	if (!game)
		return ;
	if (game->textures.wall.image)
		mlx_destroy_image(game->mlx, game->textures.wall.image);
	if (game->textures.collectible.image)
		mlx_destroy_image(game->mlx, game->textures.collectible.image);
	if (game->textures.exit.image)
		mlx_destroy_image(game->mlx, game->textures.exit.image);
	if (game->textures.exit_open.image)
		mlx_destroy_image(game->mlx, game->textures.exit_open.image);
	if (game->textures.player.image)
		mlx_destroy_image(game->mlx, game->textures.player.image);
	if (game->textures.empty.image)
		mlx_destroy_image(game->mlx, game->textures.empty.image);
	if (game->mlx_win)
		mlx_destroy_window(game->mlx, game->mlx_win);
	if (game->mlx)
	{
		mlx_destroy_display(game->mlx);
		free(game->mlx);
	}
	if (game->map)
		utils_map_cleanup(game->map, game->lines);
}

void	utils_events_error(char *msg, t_game *game)
{
	char	*tmp;

	tmp = ft_strjoin("Error\n", msg);
	perror(tmp);
	free(tmp);
	utils_events_cleanup(game);
	exit(EXIT_FAILURE);
}

int	utils_events_close(t_game *game)
{
	utils_events_cleanup(game);
	exit(EXIT_SUCCESS);
	return (0);
}

int	utils_events_key(int keycode, t_game *game)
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
		utils_events_close(game);
	if (keycode == 97 || keycode == 100 || keycode == 119 || keycode == 115)
	{
		checks_collision_walls(game);
		checks_collision_collectible(game);
		checks_collision_exit(game);
		draw(*game);
	}
	return (0);
}
