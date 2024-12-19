/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   xpm.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kjullien <kjullien@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/10 22:59:33 by kjullien          #+#    #+#             */
/*   Updated: 2024/12/19 17:46:12 by kjullien         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft/libft.h"
#include "so_long.h"
#include <fcntl.h>
#include <stddef.h>
#include <stdlib.h>
#include <unistd.h>

void	xpm_generate_write_check(int fd, char *str, int shouldFree)
{
	size_t	len;
	int		write_ret;

	len = ft_strlen(str);
	write_ret = write(fd, str, len);
	if (shouldFree)
		free(str);
	if (write_ret == -1)
		handle_error("Failed to write .xpm file...", NULL);
}
void	xpm_generate_single(int cols, int lines, char *color, char *name)
{
	int		width;
	int		height;
	char	*filename;
	int		fd;

	width = WINDOW_WIDTH / cols;
	height = WINDOW_HEIGHT / lines;
	filename = ft_strjoin3("textures/", name, ".xpm");
	fd = open(filename, O_RDWR);
	free(filename);
	if (fd == -1)
		handle_error("Failed to open .xpm file...", NULL);
	utils_xpm_generate_line_1(fd, name);
	utils_xpm_generate_line_2(fd, width, height);
	utils_xpm_generate_line_3(fd, color);
	utils_xpm_generate_line_4(fd, width, height);
	utils_xpm_generate_line_5(fd);
	close(fd);
}

void	xpm_generate_all(t_game game)
{
	xpm_generate_single(game.columns, game.lines, "#0C315B", "wall");
	xpm_generate_single(game.columns, game.lines, "#C2CBD6", "collectible");
	xpm_generate_single(game.columns, game.lines, "#C663C0", "exit");
	xpm_generate_single(game.columns, game.lines, "#39A6C9", "exit-open");
	xpm_generate_single(game.columns, game.lines, "#68A1DC", "player");
	xpm_generate_single(game.columns, game.lines, "#5C67AB", "empty");
}