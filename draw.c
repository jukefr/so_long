/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kjullien <kjullien@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/11 00:42:39 by kjullien          #+#    #+#             */
/*   Updated: 2024/12/11 01:58:07 by kjullien         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft/libft.h"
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
			else if (((char *)game.map_lst->content)[j] == 'C')
				mlx_put_image_to_window(game.mlx, game.mlx_win,
					game.textures.collectible.image, j
					* game.textures.collectible.width, i
					* game.textures.collectible.height);
			else if (((char *)game.map_lst->content)[j] == 'E')
				mlx_put_image_to_window(game.mlx, game.mlx_win,
					game.textures.exit.image, j * game.textures.exit.width, i
					* game.textures.exit.height);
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

void	draw_moves(t_game game)
{
	char	*moves;
	char	*tmp;
	char	*tmp2;

	moves = ft_itoa(game.player.moves);
	tmp = ft_strjoin("Moves: ", moves);
	free(moves);
	moves = ft_itoa(game.collectibles);
	tmp2 = tmp;
	tmp = ft_strjoin3(tmp, " Collectibles Left: ", moves);
	free(moves);
	free(tmp2);
	mlx_string_put(game.mlx, game.mlx_win, 10, WINDOW_HEIGHT - 10, 0xFFFFFFFF,
		tmp);
	free(tmp);
}

void	draw(t_game game)
{
	ft_printf("draw_fill_empty\n");
	draw_fill_empty(game);
	ft_printf("draw_map\n");
	draw_map(game);
	ft_printf("draw_player\n");
	draw_player(game);
	ft_printf("draw_moves\n");
	draw_moves(game);
}
