/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_events.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kjullien <kjullien@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/11 03:37:23 by kjullien          #+#    #+#             */
/*   Updated: 2024/12/19 17:42:33 by kjullien         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_events.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kjullien <kjullien@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/11 03:37:25 by kjullien          #+#    #+#             */
/*   Updated: 2024/12/19 15:24:34 by kjullien         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft/libft.h"
#include "minilibx/mlx.h"
#include "so_long.h"
#include <stdio.h>
#include <stdlib.h>

void	utils_close_cleanup(t_game *game)
{
	if (!game)
		return ;
	if (game->textures.wall.image)
		mlx_destroy_image(game->mlx, game->textures.wall.image);
	if (game->textures.collectible.image)
		mlx_destroy_image(game->mlx, game->textures.collectible.image);
	if (game->textures.exit.image)
		mlx_destroy_image(game->mlx, game->textures.exit.image);
	if (game->textures.exit_open.image)
		mlx_destroy_image(game->mlx, game->textures.exit_open.image);
	if (game->textures.player.image)
		mlx_destroy_image(game->mlx, game->textures.player.image);
	if (game->textures.empty.image)
		mlx_destroy_image(game->mlx, game->textures.empty.image);
	if (game->mlx_win)
		mlx_destroy_window(game->mlx, game->mlx_win);
	if (game->mlx)
	{
		mlx_destroy_display(game->mlx);
		free(game->mlx);
	}
	if (game->map)
		free_map_array(game->map, game->lines);
}

void	utils_close_handle_error(char *msg, t_game *game)
{
	char	*tmp;

	tmp = ft_strjoin("Error\n", msg);
	perror(tmp);
	free(tmp);
	utils_close_cleanup(game);
	exit(EXIT_FAILURE);
}

int	utils_close_successful(t_game *game)
{
	utils_close_cleanup(game);
	exit(EXIT_SUCCESS);
	return (0);
}
