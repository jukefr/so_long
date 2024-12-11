/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kjullien <kjullien@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/05 18:52:39 by kjullien          #+#    #+#             */
/*   Updated: 2024/12/11 01:23:24 by kjullien         ###   ########.fr       */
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

void	init_player(t_game *game)
{
	t_list	*current_line;
	int		i;
	int		j;

	current_line = game->map_lst;
	i = 0;
	while (i < game->lines)
	{
		j = 0;
		while (j < game->columns)
		{
			if (((char *)current_line->content)[j] == 'P')
			{
				game->player.x = j;
				game->player.y = i;
				game->player.x_prev = j;
				game->player.y_prev = i;
				game->player.moves = 0;
			}
			j++;
		}
		current_line = current_line->next;
		i++;
	}
}

void	check_collision(t_game *game)
{
	t_list	*current_line;
	int		i;

	current_line = game->map_lst;
	i = 0;
	while (i < game->player.y)
	{
		current_line = current_line->next;
		i++;
	}
	if (((char *)current_line->content)[game->player.x] == '1')
	{
		if (game->player.x > game->player.x_prev)
			game->player.x--;
		else if (game->player.x < game->player.x_prev)
			game->player.x++;
		else if (game->player.y > game->player.y_prev)
			game->player.y--;
		else if (game->player.y < game->player.y_prev)
			game->player.y++;
	}
	else
	{
		game->player.moves++;
	}
}

void	check_exit(t_game *game)
{
	t_list	*current_line;
	int		i;

	current_line = game->map_lst;
	i = 0;
	while (i < game->player.y)
	{
		current_line = current_line->next;
		i++;
	}
	if (((char *)current_line->content)[game->player.x] == 'E')
	{
		exit(EXIT_SUCCESS);
	}
}

void	check_collectible(t_game *game)
{
	t_list	*current_line;
	int		i;

	current_line = game->map_lst;
	i = 0;
	while (i < game->player.y)
	{
		current_line = current_line->next;
		i++;
	}
	if (((char *)current_line->content)[game->player.x] == 'C')
	{
		((char *)current_line->content)[game->player.x] = '0';
	}
}

int	key_event(int keycode, t_game *game)
{
	ft_printf("key: %i\n", keycode);
	game->player.x_prev = game->player.x;
	game->player.y_prev = game->player.y;
	if (keycode == 97)
		game->player.x--;
	else if (keycode == 100)
		game->player.x++;
	else if (keycode == 119)
		game->player.y--;
	else if (keycode == 115)
		game->player.y++;
	else if (keycode == 65307)
		exit(EXIT_SUCCESS);
	ft_printf("x: %i\n", game->player.x);
	ft_printf("y: %i\n", game->player.y);
	ft_printf("x_prev: %i\n", game->player.x_prev);
	ft_printf("y_prev: %i\n", game->player.y_prev);
	check_collision(game);
	check_collectible(game);
	check_exit(game);
	draw(*game);
	ft_printf("moves: %i\n", game->player.moves);
	return (0);
}

int	main(int argc, char *argv[])
{
	t_game	game;
	int		map_fd;
	char	*end_arg;
	int		i;
	int		j;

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
	game.map_lst = NULL;
	if (!parse_map_file(map_fd, &game.map_lst))
		handle_error("Failed to parse map file to list...");
	game.lines = ft_lstsize(game.map_lst);
	game.columns = ft_strlen(game.map_lst->content);
	init_player(&game);
	ft_printf("x: %i\n", game.player.x);
	ft_printf("y: %i\n", game.player.y);
	ft_printf("x_prev: %i\n", game.player.x_prev);
	ft_printf("y_prev: %i\n", game.player.y_prev);
	ft_printf("lines: %i\n", game.lines);
	ft_printf("columns: %i\n", game.columns);
	game.mlx_win = mlx_new_window(game.mlx, WINDOW_WIDTH / game.columns
			* game.columns, WINDOW_HEIGHT / game.lines * game.lines, "so_long");
	// generate textures
	xpm_generate(game.columns, game.lines, "red", "wall");
	xpm_generate(game.columns, game.lines, "yellow", "collectible");
	xpm_generate(game.columns, game.lines, "green", "exit");
	xpm_generate(game.columns, game.lines, "blue", "player");
	xpm_generate(game.columns, game.lines, "gray", "empty");
	// load textures
	game.textures.wall.image = mlx_xpm_file_to_image(game.mlx,
			"textures/wall.xpm", &game.textures.wall.width,
			&game.textures.wall.height);
	game.textures.collectible.image = mlx_xpm_file_to_image(game.mlx,
			"textures/collectible.xpm", &game.textures.collectible.width,
			&game.textures.collectible.height);
	game.textures.exit.image = mlx_xpm_file_to_image(game.mlx,
			"textures/exit.xpm", &game.textures.exit.width,
			&game.textures.exit.height);
	game.textures.player.image = mlx_xpm_file_to_image(game.mlx,
			"textures/player.xpm", &game.textures.player.width,
			&game.textures.player.height);
	game.textures.empty.image = mlx_xpm_file_to_image(game.mlx,
			"textures/empty.xpm", &game.textures.empty.width,
			&game.textures.empty.height);
	draw(game);
	mlx_key_hook(game.mlx_win, key_event, &game);
	mlx_loop(game.mlx);
	return (EXIT_SUCCESS);
}
