/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checks_collision.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kjullien <kjullien@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/11 01:43:08 by kjullien          #+#    #+#             */
/*   Updated: 2024/12/19 15:30:45 by kjullien         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"
#include <stdlib.h>

void	checks_collision_walls(t_game *game)
{
	if (game->player.x < 0 || game->player.x >= game->columns
		|| game->player.y < 0 || game->player.y >= game->lines)
	{
		game->player.x = game->player.x_prev;
		game->player.y = game->player.y_prev;
		return ;
	}
	if (game->map[game->player.y][game->player.x] == '1')
	{
		if (game->player.x > game->player.x_prev)
			game->player.x--;
		else if (game->player.x < game->player.x_prev)
			game->player.x++;
		else if (game->player.y > game->player.y_prev)
			game->player.y--;
		else if (game->player.y < game->player.y_prev)
			game->player.y++;
	}
	else
		game->player.moves++;
}

void	checks_collision_exit(t_game *game)
{
	if (game->map[game->player.y][game->player.x] == 'E')
	{
		if (game->collectibles == 0)
		{
			ft_printf("Solved the map in [%i] moves.\n", game->player.moves);
			utils_events(game);
			exit(EXIT_SUCCESS);
		}
	}
}

void	checks_collision_collectible(t_game *game)
{
	if (game->map[game->player.y][game->player.x] == 'C')
	{
		game->map[game->player.y][game->player.x] = '0';
		game->collectibles--;
	}
}