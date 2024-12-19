/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kjullien <kjullien@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/19 15:01:14 by kjullien          #+#    #+#             */
/*   Updated: 2024/12/19 19:15:47 by kjullien         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft/libft.h"
#include "so_long.h"
#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>

char	*utils_strjoin_3(char *one, char *two, char *three)
{
	char	*str;
	char	*tmp;

	tmp = ft_strjoin(one, two);
	str = ft_strjoin(tmp, three);
	free(tmp);
	return (str);
}

void	utils_init_checks(int map_fd, char *str, t_game *game)
{
	t_list	*temp_lst;

	map_fd = open(str, O_RDONLY);
	if (map_fd == -1)
		utils_events_error("Cannot read map file...", NULL);
	temp_lst = NULL;
	if (!utils_map_parse(map_fd, &temp_lst))
		utils_events_error("Failed to parse map file...", NULL);
	game->lines = ft_lstsize(temp_lst);
	game->columns = ft_strlen(temp_lst->content);
	game->map = utils_map_lst_to_array(temp_lst, game->lines);
	ft_lstclear(&temp_lst, free);
	if (!game->map)
		utils_events_error("Failed to convert map to array...", game);
	game->collectibles = utils_map_count_collectibles(*game);
	if (!checks_map_all(*game))
		utils_events_cleanup(game);
	utils_map_init_player(game);
	if (!checks_map_is_solvable(*game))
		utils_events_error("Map must be solvable...", game);
}
