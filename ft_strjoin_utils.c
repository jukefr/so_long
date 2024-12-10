/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strjoin_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kjullien <kjullien@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/10 22:55:00 by kjullien          #+#    #+#             */
/*   Updated: 2024/12/10 23:02:00 by kjullien         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft/libft.h"
#include <stdlib.h>

char	*ft_strjoin3(char *one, char *two, char *three)
{
	char *str;
	char *tmp;

	tmp = ft_strjoin(one, two);
	str = ft_strjoin(tmp, three);
	free(tmp);
	return (str);
}