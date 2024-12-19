/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_map_2.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kjullien <kjullien@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/19 18:13:06 by kjullien          #+#    #+#             */
/*   Updated: 2024/12/19 18:14:48 by kjullien         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	utils_map_init_player(t_game *game)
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

int	utils_map_count_collectibles(t_game game)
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
