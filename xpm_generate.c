/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   xpm_generate.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kjullien <kjullien@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/10 22:59:33 by kjullien          #+#    #+#             */
/*   Updated: 2024/12/11 05:27:28 by kjullien         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft/libft.h"
#include "so_long.h"
#include <fcntl.h>
#include <stddef.h>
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
		handle_error("Failed to write .xpm file...", NULL);
}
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
		handle_error("Failed to open .xpm file...", NULL);
	xpm_write_line1(fd, name);
	xpm_write_line2(fd, width, height);
	xpm_write_line3(fd, color);
	xpm_write_line4(fd, width, height);
	xpm_write_line5(fd);
	close(fd);
}