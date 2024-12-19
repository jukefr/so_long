/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kjullien <kjullien@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/19 15:01:14 by kjullien          #+#    #+#             */
/*   Updated: 2024/12/19 15:24:48 by kjullien         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft/libft.h"
#include "so_long.h"
#include <stdlib.h>

char	*ft_strjoin3(char *one, char *two, char *three)
{
	char	*str;
	char	*tmp;

	tmp = ft_strjoin(one, two);
	str = ft_strjoin(tmp, three);
	free(tmp);
	return (str);
}
