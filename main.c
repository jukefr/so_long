/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kjullien <kjullien@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/05 18:52:39 by kjullien          #+#    #+#             */
/*   Updated: 2024/12/10 22:40:41 by kjullien         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft/libft.h"
#include "main.h"
#include "minilibx/mlx.h"
#include <fcntl.h>
#include <stddef.h>
#include <stdlib.h>
#include <unistd.h>

t_list	**parse_map_file(int fd, t_list **lst)
{
	char	*line;
	t_list	*new;

	line = get_next_line(fd);
	while (line)
	{
		ft_printf("%s", line);
		if (!line)
			return (lst);
		new = ft_lstnew(line);
		if (!new)
		{
			ft_lstclear(lst, free);
			return (NULL);
		}
		ft_lstadd_back(lst, new);
		line = get_next_line(fd);
	}
	close(fd);
	return (lst);
}

int	key_event(int keycode)
{
	ft_printf("key: %i\n", keycode);
	if (keycode == 65307)
		exit(EXIT_SUCCESS);
	return (0);
}

char	*ft_strjoin3(char *one, char *two, char *three)
{
	char	*str;
	char	*tmp;

	tmp = ft_strjoin(one, two);
	str = ft_strjoin(tmp, three);
	free(tmp);
	return (str);
}

void	handle_error(char *msg)
{
	ft_printf("Error\n%s\n", msg);
	exit(EXIT_FAILURE);
}

void	xpm_write_check(int fd, char *str, int shouldFree)
{
	size_t	len;
	int		write_ret;

	len = ft_strlen(str);
	write_ret = write(fd, str, len);
	if (shouldFree)
		free(str);
	if (write_ret == -1)
		handle_error("Failed to write .xpm file...");
}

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
		handle_error("Failed to parse width when writing .xpm file...");
	xpm_write_check(fd, tmp, 1);
	xpm_write_check(fd, " ", 0);
	tmp = ft_itoa(height);
	if (!tmp)
		handle_error("Failed to parse height when writing .xpm file...");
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
		if (j != width - 1)
			xpm_write_check(fd, "\",\n", 0);
		i++;
	}
}

void	xpm_write_line5(int fd)
{
	xpm_write_check(fd, "};", 0);
}

void	xpm_generate(int cols, int lines, char *color, char *name)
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
		handle_error("Failed to open .xpm file...");
	xpm_write_line1(fd, name);
	xpm_write_line2(fd, width, height);
	xpm_write_line3(fd, color);
	xpm_write_line4(fd, width, height);
	xpm_write_line5(fd);
	close(fd);
}

int	main(int argc, char *argv[])
{
	void	*mlx;
	int		map_fd;
	char	*end_arg;
	t_list	*map_lst;
	void	*mlx_win;
	int		lines;
	int		columns;
	void	*wall;
	int		wall_width;
	int		wall_height;

	mlx = mlx_init();
	if (argc != 2)
	{
		ft_printf("Error\nusage: ./so_long <.ber_map_path>\n");
		exit(EXIT_FAILURE);
	}
	end_arg = ft_substr(argv[1], ft_strlen(argv[1]) - 4, ft_strlen(argv[1])
			- 1);
	if (ft_strncmp(".ber", end_arg, 4))
	{
		ft_printf("Error\nmap path does not end in .ber\n");
		exit(EXIT_FAILURE);
	}
	map_fd = open(argv[1], O_RDONLY);
	if (map_fd == -1)
	{
		ft_printf("Error\ncannot read map file\n");
		exit(EXIT_FAILURE);
	}
	map_lst = NULL;
	if (!parse_map_file(map_fd, &map_lst))
	{
		ft_printf("Error\nfailed to parse map file to list\n");
		exit(EXIT_FAILURE);
	}
	lines = ft_lstsize(map_lst);
	columns = ft_strlen(map_lst->content);
	(void)lines;
	(void)columns;
	mlx_win = mlx_new_window(mlx, WINDOW_WIDTH, WINDOW_HEIGHT, "so_long");
	xpm_generate(columns, lines, "red", "wall");
	xpm_generate(columns, lines, "blue", "collectible");
	xpm_generate(columns, lines, "green", "exit");
	xpm_generate(columns, lines, "yellow", "player");
	xpm_generate(columns, lines, "gray", "empty");
	wall = mlx_xpm_file_to_image(mlx, "textures/wall.xpm", &wall_width,
			&wall_height);
	mlx_put_image_to_window(mlx, mlx_win, wall, 0, 0);
	mlx_key_hook(mlx_win, key_event, NULL);
	mlx_loop(mlx);
	return (EXIT_SUCCESS);
}
