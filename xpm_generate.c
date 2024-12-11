/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   xpm_generate.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kjullien <kjullien@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/10 22:59:33 by kjullien          #+#    #+#             */
/*   Updated: 2024/12/11 01:25:33 by kjullien         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"
#include <fcntl.h>
#include <stddef.h>
#include <stdlib.h>
#include <unistd.h>

void	xpm_generate(int cols, int lines, char *color, char *name)
{
	int width;
	int height;
	char *filename;
	int fd;

	width = WINDOW_WIDTH / cols;
	height = WINDOW_HEIGHT / lines;
	filename = ft_strjoin3("textures/", name, ".xpm");
	fd = open(filename, O_RDWR);
	free(filename);
	if (fd == -1)
		handle_error("Failed to open .xpm file...");
	xpm_write_line1(fd, name);
	xpm_write_line2(fd, width, height);
	xpm_write_line3(fd, color);
	xpm_write_line4(fd, width, height);
	xpm_write_line5(fd);
	close(fd);
}