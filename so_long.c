/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kjullien <kjullien@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/05 18:52:39 by kjullien          #+#    #+#             */
/*   Updated: 2024/12/19 18:14:48 by kjullien         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft/libft.h"
#include "minilibx/mlx.h"
#include "so_long.h"
#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>

int	main(int argc, char *argv[])
{
	t_game	game;
	int		map_fd;
	char	*end_arg;
	t_list	*temp_lst;

	game.mlx = mlx_init();
	if (argc != 2)
		handle_error("Usage: ./so_long <.ber_map_path>", NULL);
	end_arg = ft_substr(argv[1], ft_strlen(argv[1]) - 4, ft_strlen(argv[1])
			- 1);
	if (ft_strncmp(".ber", end_arg, 4))
		handle_error("Map path does not end in .ber...", NULL);
	free(end_arg);
	map_fd = open(argv[1], O_RDONLY);
	if (map_fd == -1)
		handle_error("Cannot read map file...", NULL);
	temp_lst = NULL;
	if (!parse_map_file(map_fd, &temp_lst))
		handle_error("Failed to parse map file...", NULL);
	game.lines = ft_lstsize(temp_lst);
	game.columns = ft_strlen(temp_lst->content);
	game.map = lst_to_array(temp_lst, game.lines);
	ft_lstclear(&temp_lst, free);
	if (!game.map)
		handle_error("Failed to convert map to array...", &game);
	game.collectibles = utils_map_count_collectibles(game);
	if (!map_checks_validate_map(game))
	{
		cleanup(&game);
		return (EXIT_FAILURE);
	}
	utils_map_init_player(&game);
	if (!map_checks_is_solvable(game))
		handle_error("Map must be solvable...", &game);
	game.mlx_win = mlx_new_window(game.mlx, WINDOW_WIDTH / game.columns
			* game.columns, WINDOW_HEIGHT / game.lines * game.lines, "so_long");
	xpm_generate_all(game);
	xpm_load(&game);
	draw(game);
	mlx_hook(game.mlx_win, 17, 0L, &successful_close, &game);
	mlx_key_hook(game.mlx_win, utils_event_key, &game);
	mlx_loop(game.mlx);
	cleanup(&game);
	return (EXIT_SUCCESS);
}
