/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_draw.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kjullien <kjullien@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/11 00:42:39 by kjullien          #+#    #+#             */
/*   Updated: 2024/12/29 11:55:41 by kjullien         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft/libft.h"
#include "minilibx/mlx.h"
#include "so_long.h"
#include <stdlib.h>

void	utils_draw_fill_empty(t_game game)
{
	int	i;
	int	j;

	i = 0;
	while (i < game.lines)
	{
		j = 0;
		while (j < game.columns)
		{
			mlx_put_image_to_window(game.mlx, game.mlx_win,
				game.textures.empty.image, j * game.textures.empty.width, i
				* game.textures.empty.height);
			j++;
		}
		i++;
	}
}

void	utils_draw_exit(t_game game, int i, int j)
{
	if (game.collectibles == 0)
	{
		mlx_put_image_to_window(game.mlx, game.mlx_win,
			game.textures.exit_open.image, j * game.textures.exit_open.width, i
			* game.textures.exit_open.height);
	}
	else
	{
		mlx_put_image_to_window(game.mlx, game.mlx_win,
			game.textures.exit.image, j * game.textures.exit.width, i
			* game.textures.exit.height);
	}
}

void	utils_draw_map(t_game game)
{
	int	i;
	int	j;

	i = 0;
	while (i < game.lines)
	{
		j = 0;
		while (j < game.columns)
		{
			if (game.map[i][j] == '1')
				mlx_put_image_to_window(game.mlx, game.mlx_win,
					game.textures.wall.image, j * game.textures.wall.width, i
					* game.textures.wall.height);
			else if (game.map[i][j] == 'C')
				mlx_put_image_to_window(game.mlx, game.mlx_win,
					game.textures.collectible.image, j
					* game.textures.collectible.width, i
					* game.textures.collectible.height);
			else if (game.map[i][j] == 'E')
				utils_draw_exit(game, i, j);
			j++;
		}
		i++;
	}
}

void	utils_draw_player(t_game game)
{
	mlx_put_image_to_window(game.mlx, game.mlx_win, game.textures.player.image,
		game.player.x * game.textures.player.width, game.player.y
		* game.textures.player.height);
}

void	utils_draw_text(t_game game)
{
	char	*moves;

	moves = ft_itoa(game.player.moves);
	mlx_string_put(game.mlx, game.mlx_win, 10, 10, 0x000000, moves);
	ft_printf("Moves: %s\n", moves);
	free(moves);
}
