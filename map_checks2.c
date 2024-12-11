/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_checks2.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kjullien <kjullien@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/11 03:22:32 by kjullien          #+#    #+#             */
/*   Updated: 2024/12/11 05:23:01 by kjullien         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	map_checks_is_walled(t_game game)
{
	int	i;
	int	j;

	if (!game.map)
		return (0);
	i = 0;
	while (i < game.lines)
	{
		j = 0;
		while (j < game.columns)
		{
			if (i == 0 || i == game.lines - 1)
			{
				if (game.map[i][j] != '1')
					return (0);
			}
			else if (j == 0 || j == game.columns - 1)
				if (game.map[i][j] != '1')
					return (0);
			j++;
		}
		i++;
	}
	return (1);
}

int	map_checks_is_solvable(t_game game)
{
	char	**map;
	t_game	temp_game;

	temp_game = game;
	temp_game.exit_reachable = 0;
	map = game.map;
	if (!map)
		return (0);
	flood_fill(map, game.player.x, game.player.y, &temp_game);
	free_map_array(map, game.lines);
	return (temp_game.collectibles == 0 && temp_game.exit_reachable);
}
int	map_checks_validate_map(t_game game)
{
	if (!map_checks_is_rectangle(game))
		handle_error("Map is not rectangular", &game);

	if (!map_checks_is_5_characters(game))
		handle_error("Map contains invalid characters", &game);

	if (!map_checks_is_exit(game))
		handle_error("Map must have exactly one exit", &game);

	if (!map_checks_is_player(game))
		handle_error("Map must have exactly one player", &game);

	if (!map_checks_is_collectibles(game))
		handle_error("Map must have at least one collectible", &game);

	if (!map_checks_is_walled(game))
		handle_error("Map must be surrounded by walls", &game);

	return (1);
}