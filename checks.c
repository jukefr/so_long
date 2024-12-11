/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checks.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kjullien <kjullien@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/11 01:43:08 by kjullien          #+#    #+#             */
/*   Updated: 2024/12/11 02:09:25 by kjullien         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"
#include <stdlib.h>

void	check_collision(t_game *game)
{
	t_list	*current_line;
	int		i;

	current_line = game->map_lst;
	i = 0;
	while (i < game->player.y && current_line)
	{
		current_line = current_line->next;
		i++;
	}
	if (!current_line)
		return ;
	if (((char *)current_line->content)[game->player.x] == '1')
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
	{
		game->player.moves++;
	}
}

void	check_exit(t_game *game)
{
	t_list	*current_line;
	int		i;

	current_line = game->map_lst;
	i = 0;
	while (i < game->player.y && current_line)
	{
		current_line = current_line->next;
		i++;
	}
	if (!current_line)
		return ;
	if (((char *)current_line->content)[game->player.x] == 'E')
	{
		if (game->collectibles == 0)
		{
			// TODO: cleanup everything
			exit(EXIT_SUCCESS);
		}
	}
}

void	check_collectible(t_game *game)
{
	t_list *current_line;
	int i;

	current_line = game->map_lst;
	i = 0;
	while (i < game->player.y && current_line)
	{
		current_line = current_line->next;
		i++;
	}
	if (!current_line)
		return ;
	if (((char *)current_line->content)[game->player.x] == 'C')
	{
		((char *)current_line->content)[game->player.x] = '0';
		game->collectibles--;
	}
}