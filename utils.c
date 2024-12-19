/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kjullien <kjullien@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/19 15:01:14 by kjullien          #+#    #+#             */
/*   Updated: 2024/12/19 17:40:35 by kjullien         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft/libft.h"
#include <stdlib.h>

char	*utils_strjoin_3(char *one, char *two, char *three)
{
	char	*str;
	char	*tmp;

	tmp = ft_strjoin(one, two);
	str = ft_strjoin(tmp, three);
	free(tmp);
	return (str);
}
