/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checks_map_2.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kjullien <kjullien@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/11 03:22:32 by kjullien          #+#    #+#             */
/*   Updated: 2024/12/19 18:20:37 by kjullien         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"
#include <stdlib.h>

int	checks_map_is_walled(t_game game)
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

int	checks_map_is_solvable(t_game game)
{
	char	**map_copy;
	t_game	temp_game;
	int		i;

	temp_game = game;
	temp_game.exit_reachable = 0;
	map_copy = malloc(sizeof(char *) * game.lines);
	if (!map_copy)
		return (0);
	i = 0;
	while (i < game.lines)
	{
		map_copy[i] = ft_strdup(game.map[i]);
		if (!map_copy[i])
		{
			utils_map_cleanup(map_copy, i);
			return (0);
		}
		i++;
	}
	temp_game.map = map_copy;
	utils_map_flood_fill(map_copy, game.player.x, game.player.y, &temp_game);
	utils_map_cleanup(map_copy, game.lines);
	return (temp_game.collectibles == 0 && temp_game.exit_reachable);
}

int	checks_map_all(t_game game)
{
	if (!checks_map_is_rectangle(game))
		utils_events_error("Map is not rectangular...", &game);
	if (!checks_map_5_char(game))
		utils_events_error("Map contains invalid characters...", &game);
	if (!checks_map_is_exit(game))
		utils_events_error("Map must have exactly one exit...", &game);
	if (!checks_map_is_player(game))
		utils_events_error("Map must have exactly one player...", &game);
	if (!checks_map_is_collectibles(game))
		utils_events_error("Map must have at least one collectible...", &game);
	if (!checks_map_is_walled(game))
		utils_events_error("Map must be surrounded by walls...", &game);
	return (1);
}
