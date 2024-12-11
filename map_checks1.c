/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_checks1.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kjullien <kjullien@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/11 03:22:32 by kjullien          #+#    #+#             */
/*   Updated: 2024/12/11 03:35:04 by kjullien         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	map_checks_is_5_characters(t_game game)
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
			if (game.map[i][j] != '0' && game.map[i][j] != '1'
				&& game.map[i][j] != 'E' && game.map[i][j] != 'P'
				&& game.map[i][j] != 'C')
				return (0);
			j++;
		}
		i++;
	}
	return (1);
}

int	map_checks_is_exit(t_game game)
{
	int	i;
	int	j;
	int	exit_count;

	if (!game.map)
		return (0);
	i = 0;
	exit_count = 0;
	while (i < game.lines)
	{
		j = 0;
		while (j < game.columns)
		{
			if (game.map[i][j] == 'E')
				exit_count++;
			j++;
		}
		i++;
	}
	return (exit_count == 1);
}

int	map_checks_is_player(t_game game)
{
	int	i;
	int	j;
	int	player_count;

	if (!game.map)
		return (0);
	i = 0;
	player_count = 0;
	while (i < game.lines)
	{
		j = 0;
		while (j < game.columns)
		{
			if (game.map[i][j] == 'P')
				player_count++;
			j++;
		}
		i++;
	}
	return (player_count == 1);
}

int	map_checks_is_collectibles(t_game game)
{
	int	i;
	int	j;
	int	collectible_count;

	if (!game.map)
		return (0);
	i = 0;
	collectible_count = 0;
	while (i < game.lines)
	{
		j = 0;
		while (j < game.columns)
		{
			if (game.map[i][j] == 'C')
				collectible_count++;
			j++;
		}
		i++;
	}
	return (collectible_count >= 1);
}

int	map_checks_is_rectangle(t_game game)
{
	int	i;
	int	line_length;

	if (!game.map || !game.map[0])
		return (0);
	line_length = ft_strlen(game.map[0]);
	i = 1;
	while (i < game.lines)
	{
		if (ft_strlen(game.map[i]) != line_length)
			return (0);
		i++;
	}
	return (1);
}
