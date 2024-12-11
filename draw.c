/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kjullien <kjullien@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/11 00:42:39 by kjullien          #+#    #+#             */
/*   Updated: 2024/12/11 00:44:38 by kjullien         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minilibx/mlx.h"
#include "so_long.h"
#include <stdlib.h>

void	draw_fill_empty(t_game game)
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
		game.map_lst = game.map_lst->next;
		i++;
	}
}

void	draw_map(t_game game)
{
	int	i;
	int	j;

	i = 0;
	while (i < game.lines)
	{
		j = 0;
		while (j < game.columns)
		{
			if (((char *)game.map_lst->content)[j] == '1')
				mlx_put_image_to_window(game.mlx, game.mlx_win,
					game.textures.wall.image, j * game.textures.wall.width, i
					* game.textures.wall.height);
			// else if (((char *)map_lst->content)[j] == '0')
			// 	mlx_put_image_to_window(game.mlx, game.mlx_win,
			// 		textures.empty.image, j * textures.empty.width, i
			// 		* textures.empty.height);
			else if (((char *)game.map_lst->content)[j] == 'C')
				mlx_put_image_to_window(game.mlx, game.mlx_win,
					game.textures.collectible.image, j
					* game.textures.collectible.width, i
					* game.textures.collectible.height);
			else if (((char *)game.map_lst->content)[j] == 'E')
				mlx_put_image_to_window(game.mlx, game.mlx_win,
					game.textures.exit.image, j * game.textures.exit.width, i
					* game.textures.exit.height);
			// else if (((char *)map_lst->content)[j] == 'P')
			// 	mlx_put_image_to_window(game.mlx, game.mlx_win,
			// 		textures.player.image, j * textures.player.width, i
			// 		* textures.player.height);
			j++;
		}
		game.map_lst = game.map_lst->next;
		i++;
	}
}

void	draw_player(t_game game)
{
	mlx_put_image_to_window(game.mlx, game.mlx_win, game.textures.player.image,
		game.player.x * game.textures.player.width, game.player.y
		* game.textures.player.height);
}

void	draw(t_game game)
{
	draw_fill_empty(game);
	draw_map(game);
	draw_player(game);
}
