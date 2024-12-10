/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kjullien <kjullien@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/05 18:52:39 by kjullien          #+#    #+#             */
/*   Updated: 2024/12/10 23:34:02 by kjullien         ###   ########.fr       */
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
	char	*tmp;

	line = get_next_line(fd);
	tmp = line;
	line = ft_strtrim(line, "\n");
	free(tmp);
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

void	draw_map(t_game game, t_list *map_lst, t_textures textures, int lines,
		int columns)
{
	int	i;
	int	j;

	i = 0;
	while (i < lines)
	{
		j = 0;
		while (j < columns)
		{
			if (((char *)map_lst->content)[j] == '1')
				mlx_put_image_to_window(game.mlx, game.mlx_win,
					textures.wall.image, j * textures.wall.width, i
					* textures.wall.height);
			else if (((char *)map_lst->content)[j] == '0')
				mlx_put_image_to_window(game.mlx, game.mlx_win,
					textures.empty.image, j * textures.empty.width, i
					* textures.empty.height);
			else if (((char *)map_lst->content)[j] == 'C')
				mlx_put_image_to_window(game.mlx, game.mlx_win,
					textures.collectible.image, j * textures.collectible.width,
					i * textures.collectible.height);
			else if (((char *)map_lst->content)[j] == 'E')
				mlx_put_image_to_window(game.mlx, game.mlx_win,
					textures.exit.image, j * textures.exit.width, i
					* textures.exit.height);
			else if (((char *)map_lst->content)[j] == 'P')
				mlx_put_image_to_window(game.mlx, game.mlx_win,
					textures.player.image, j * textures.player.width, i
					* textures.player.height);
			j++;
		}
		map_lst = map_lst->next;
		i++;
	}
}

int	main(int argc, char *argv[])
{
	t_game		game;
	int			map_fd;
	char		*end_arg;
	t_list		*map_lst;
	int			lines;
	int			columns;
	t_textures	textures;
	int			i;
	int			j;

	game.mlx = mlx_init();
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
	ft_printf("lines: %i\n", lines);
	ft_printf("columns: %i\n", columns);
	game.mlx_win = mlx_new_window(game.mlx, WINDOW_WIDTH / columns * columns,
			WINDOW_HEIGHT / lines * lines, "so_long");
	// generate textures
	xpm_generate(columns, lines, "red", "wall");
	xpm_generate(columns, lines, "yellow", "collectible");
	xpm_generate(columns, lines, "green", "exit");
	xpm_generate(columns, lines, "blue", "player");
	xpm_generate(columns, lines, "gray", "empty");
	// load textures
	textures.wall.image = mlx_xpm_file_to_image(game.mlx, "textures/wall.xpm",
			&textures.wall.width, &textures.wall.height);
	textures.collectible.image = mlx_xpm_file_to_image(game.mlx,
			"textures/collectible.xpm", &textures.collectible.width,
			&textures.collectible.height);
	textures.exit.image = mlx_xpm_file_to_image(game.mlx, "textures/exit.xpm",
			&textures.exit.width, &textures.exit.height);
	textures.player.image = mlx_xpm_file_to_image(game.mlx,
			"textures/player.xpm", &textures.player.width,
			&textures.player.height);
	textures.empty.image = mlx_xpm_file_to_image(game.mlx, "textures/empty.xpm",
			&textures.empty.width, &textures.empty.height);
	draw_map(game, map_lst, textures, lines, columns);
	mlx_key_hook(game.mlx_win, key_event, NULL);
	mlx_loop(game.mlx);
	return (EXIT_SUCCESS);
}
