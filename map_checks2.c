/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_checks2.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kjullien <kjullien@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/11 03:22:32 by kjullien          #+#    #+#             */
/*   Updated: 2024/12/11 05:42:25 by kjullien         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"
#include <stdlib.h>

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
			free_map_array(map_copy, i);
			return (0);
		}
		i++;
	}
	temp_game.map = map_copy;
	flood_fill(map_copy, game.player.x, game.player.y, &temp_game);
	free_map_array(map_copy, game.lines);
	return (temp_game.collectibles == 0 && temp_game.exit_reachable);
}
int	map_checks_validate_map(t_game game)
{
	if (!map_checks_is_rectangle(game))
		handle_error("Map is not rectangular...", &game);

	if (!map_checks_is_5_characters(game))
		handle_error("Map contains invalid characters...", &game);

	if (!map_checks_is_exit(game))
		handle_error("Map must have exactly one exit...", &game);

	if (!map_checks_is_player(game))
		handle_error("Map must have exactly one player...", &game);

	if (!map_checks_is_collectibles(game))
		handle_error("Map must have at least one collectible...", &game);

	if (!map_checks_is_walled(game))
		handle_error("Map must be surrounded by walls...", &game);

	return (1);
}