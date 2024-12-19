/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kjullien <kjullien@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/11 02:58:37 by kjullien          #+#    #+#             */
/*   Updated: 2024/12/19 17:45:05 by kjullien         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft/libft.h"
#include "so_long.h"
#include <stdlib.h>
#include <unistd.h>

t_list	**utils_map_parse(int fd, t_list **lst)
{
	char	*line;
	t_list	*new;
	char	*tmp;

	line = get_next_line(fd);
	while (line)
	{
		if (!line)
			return (lst);
		tmp = ft_strtrim(line, "\n");
		free(line);
		if (!tmp)
			return (NULL);
		new = ft_lstnew(tmp);
		if (!new)
		{
			free(tmp);
			ft_lstclear(lst, free);
			return (NULL);
		}
		ft_lstadd_back(lst, new);
		line = get_next_line(fd);
	}
	close(fd);
	return (lst);
}

void	utils_map_cleanup(char **map, int lines)
{
	int	i;

	i = 0;
	while (i < lines)
	{
		free(map[i]);
		i++;
	}
	free(map);
}

char	**utils_map_lst_to_array(t_list *lst, int lines)
{
	char	**map;
	t_list	*current;
	int		i;

	map = malloc(sizeof(char *) * (lines + 1));
	if (!map)
		return (NULL);
	current = lst;
	i = 0;
	while (current)
	{
		map[i] = ft_strdup(current->content);
		if (!map[i])
		{
			utils_map_cleanup(map, i);
			return (NULL);
		}
		current = current->next;
		i++;
	}
	map[i] = NULL;
	return (map);
}

void	utils_map_flood_fill(char **map, int x, int y, t_game *game)
{
	if (x < 0 || y < 0 || x >= game->columns || y >= game->lines)
		return ;
	if (map[y][x] == '1' || map[y][x] == 'F')
		return ;
	if (map[y][x] == 'C')
		game->collectibles--;
	else if (map[y][x] == 'E')
		game->exit_reachable = 1;
	map[y][x] = 'F';
	utils_map_flood_fill(map, x + 1, y, game);
	utils_map_flood_fill(map, x - 1, y, game);
	utils_map_flood_fill(map, x, y + 1, game);
	utils_map_flood_fill(map, x, y - 1, game);
}
