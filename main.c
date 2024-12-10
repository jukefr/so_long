/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kjullien <kjullien@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/05 18:52:39 by kjullien          #+#    #+#             */
/*   Updated: 2024/12/10 04:18:25 by kjullien         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft/libft.h"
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
	mlx_win = mlx_new_window(mlx, columns*100, lines*100, "so_long");
	wall = mlx_xpm_file_to_image(mlx, "textures/wall.xpm", &wall_width, &wall_height);
	mlx_put_image_to_window(mlx, mlx_win, wall, 0, 0);
	mlx_key_hook(mlx_win, key_event, NULL);
	mlx_loop(mlx);
	return (EXIT_SUCCESS);
}
