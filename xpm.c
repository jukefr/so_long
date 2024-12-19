/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   xpm.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kjullien <kjullien@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/10 22:59:33 by kjullien          #+#    #+#             */
/*   Updated: 2024/12/19 18:26:08 by kjullien         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft/libft.h"
#include "minilibx/mlx.h"
#include "so_long.h"
#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>

void	xpm_write_check(int fd, char *str, int shouldFree)
{
	size_t	len;
	int		write_ret;

	len = ft_strlen(str);
	write_ret = write(fd, str, len);
	if (shouldFree)
		free(str);
	if (write_ret == -1)
		utils_events_error("Failed to write .xpm file...", NULL);
}

void	xpm_single(int cols, int lines, char *color, char *name)
{
	int		width;
	int		height;
	char	*filename;
	int		fd;

	width = WINDOW_WIDTH / cols;
	height = WINDOW_HEIGHT / lines;
	filename = utils_strjoin_3("textures/", name, ".xpm");
	fd = open(filename, O_RDWR);
	free(filename);
	if (fd == -1)
		utils_events_error("Failed to open .xpm file...", NULL);
	utils_xpm_generate_line_1(fd, name);
	utils_xpm_generate_line_2(fd, width, height);
	utils_xpm_generate_line_3(fd, color);
	utils_xpm_generate_line_4(fd, width, height);
	utils_xpm_generate_line_5(fd);
	close(fd);
}

void	xpm_all(t_game game)
{
	xpm_single(game.columns, game.lines, "#0C315B", "wall");
	xpm_single(game.columns, game.lines, "#C2CBD6", "collectible");
	xpm_single(game.columns, game.lines, "#C663C0", "exit");
	xpm_single(game.columns, game.lines, "#39A6C9", "exit-open");
	xpm_single(game.columns, game.lines, "#68A1DC", "player");
	xpm_single(game.columns, game.lines, "#5C67AB", "empty");
}

void	xpm_load(t_game *game)
{
	game->textures.wall.image = mlx_xpm_file_to_image(game->mlx,
			"textures/wall.xpm", &game->textures.wall.width,
			&game->textures.wall.height);
	game->textures.collectible.image = mlx_xpm_file_to_image(game->mlx,
			"textures/collectible.xpm", &game->textures.collectible.width,
			&game->textures.collectible.height);
	game->textures.exit.image = mlx_xpm_file_to_image(game->mlx,
			"textures/exit.xpm", &game->textures.exit.width,
			&game->textures.exit.height);
	game->textures.exit_open.image = mlx_xpm_file_to_image(game->mlx,
			"textures/exit-open.xpm", &game->textures.exit_open.width,
			&game->textures.exit_open.height);
	game->textures.player.image = mlx_xpm_file_to_image(game->mlx,
			"textures/player.xpm", &game->textures.player.width,
			&game->textures.player.height);
	game->textures.empty.image = mlx_xpm_file_to_image(game->mlx,
			"textures/empty.xpm", &game->textures.empty.width,
			&game->textures.empty.height);
}
