/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kjullien <kjullien@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/05 18:52:39 by kjullien          #+#    #+#             */
/*   Updated: 2024/12/29 08:02:31 by kjullien         ###   ########.fr       */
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

	game.mlx = mlx_init();
	if (argc != 2)
		utils_events_error("Usage: ./so_long <.ber_map_path>", NULL);
	end_arg = ft_substr(argv[1], ft_strlen(argv[1]) - 4, ft_strlen(argv[1])
			- 1);
	if (ft_strncmp(".ber", end_arg, 4))
		utils_events_error("Map path does not end in .ber...", NULL);
	free(end_arg);
	map_fd = 0;
	utils_init_checks(map_fd, argv[1], &game);
	game.mlx_win = mlx_new_window(game.mlx, WINDOW_WIDTH / game.columns
			* game.columns, WINDOW_HEIGHT / game.lines * game.lines, "so_long");
	xpm_all(game);
	xpm_load(&game);
	draw(game);
	mlx_hook(game.mlx_win, 17, 0L, &utils_events_close, &game);
	mlx_key_hook(game.mlx_win, utils_events_key, &game);
	mlx_loop(game.mlx);
	utils_events_cleanup(&game);
	return (EXIT_SUCCESS);
}
