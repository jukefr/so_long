/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_xpm_generate.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kjullien <kjullien@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/10 22:52:22 by kjullien          #+#    #+#             */
/*   Updated: 2024/12/19 15:23:30 by kjullien         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft/libft.h"
#include "so_long.h"

void	xpm_write_line1(int fd, char *name)
{
	xpm_write_check(fd, "static char *", 0);
	xpm_write_check(fd, name, 0);
	xpm_write_check(fd, "[] = {\n", 0);
}

void	xpm_write_line2(int fd, int width, int height)
{
	char	*tmp;

	xpm_write_check(fd, "\"", 0);
	tmp = ft_itoa(width);
	if (!tmp)
		handle_error("Failed to parse width when writing .xpm file...", NULL);
	xpm_write_check(fd, tmp, 1);
	xpm_write_check(fd, " ", 0);
	tmp = ft_itoa(height);
	if (!tmp)
		handle_error("Failed to parse height when writing .xpm file...", NULL);
	xpm_write_check(fd, tmp, 1);
	xpm_write_check(fd, " 1 1 \",\n", 0);
}

void	xpm_write_line3(int fd, char *color)
{
	xpm_write_check(fd, "\"  c ", 0);
	xpm_write_check(fd, color, 0);
	xpm_write_check(fd, "\",\n", 0);
}

void	xpm_write_line4(int fd, int width, int height)
{
	int	i;
	int	j;

	i = 0;
	while (i < height)
	{
		xpm_write_check(fd, "\"", 0);
		j = 0;
		while (j < width)
		{
			xpm_write_check(fd, " ", 0);
			j++;
		}
		if (i != height - 1)
			xpm_write_check(fd, "\",\n", 0);
		else
			xpm_write_check(fd, "\"\n", 0);
		i++;
	}
}

void	xpm_write_line5(int fd)
{
	xpm_write_check(fd, "};", 0);
}
