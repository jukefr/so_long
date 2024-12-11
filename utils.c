/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kjullien <kjullien@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/11 03:37:25 by kjullien          #+#    #+#             */
/*   Updated: 2024/12/11 05:32:27 by kjullien         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft/libft.h"
#include "minilibx/mlx.h"
#include "so_long.h"
#include <stdio.h>
#include <stdlib.h>

char	*ft_strjoin3(char *one, char *two, char *three)
{
	char	*str;
	char	*tmp;

	tmp = ft_strjoin(one, two);
	str = ft_strjoin(tmp, three);
	free(tmp);
	return (str);
}

void	cleanup(t_game *game)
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

void	handle_error(char *msg, t_game *game)
{
	char	*tmp;

	tmp = ft_strjoin3("Error\n", msg, "\n");
	perror(tmp);
	free(tmp);
	cleanup(game);
	exit(EXIT_FAILURE);
}
