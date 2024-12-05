/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kjullien <kjullien@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/05 18:52:39 by kjullien          #+#    #+#             */
/*   Updated: 2024/12/05 20:19:07 by kjullien         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf/libftprintf.h"
#include "libft/libft.h"
#include "minilibx/mlx.h"
#include <fcntl.h>
#include <stdlib.h>

int	main(int argc, char *argv[])
{
	void	*mlx;
	int		map_fd;
	char	*end_arg;

	mlx = mlx_init();
	mlx_new_window(mlx, 150, 150, "test");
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
	while (1)
	{
	}
	return (EXIT_SUCCESS);
}
