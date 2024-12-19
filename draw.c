/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kjullien <kjullien@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/19 15:14:59 by kjullien          #+#    #+#             */
/*   Updated: 2024/12/19 18:21:19 by kjullien         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	draw(t_game game)
{
	utils_draw_fill_empty(game);
	utils_draw_map(game);
	utils_draw_player(game);
	utils_draw_text(game);
}
