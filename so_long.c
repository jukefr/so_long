/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kjullien <kjullien@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/05 18:52:39 by kjullien          #+#    #+#             */
/*   Updated: 2024/12/10 23:07:27 by kjullien         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft/libft.h"
#include "minilibx/mlx.h"
#include "so_long.h"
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
		handle_error("Usage: ./so_long <.ber_map_path>");
	end_arg = ft_substr(argv[1], ft_strlen(argv[1]) - 4, ft_strlen(argv[1])
			- 1);
	if (ft_strncmp(".ber", end_arg, 4))
		handle_error("Map path does not end in .ber...");
	map_fd = open(argv[1], O_RDONLY);
	if (map_fd == -1)
		handle_error("Cannot read map file...");
	map_lst = NULL;
	if (!parse_map_file(map_fd, &map_lst))
		handle_error("Failed to parse map file to list...");
	lines = ft_lstsize(map_lst);
	columns = ft_strlen(map_lst->content);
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
