/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kjullien <kjullien@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/11 03:37:25 by kjullien          #+#    #+#             */
/*   Updated: 2024/12/11 03:38:06 by kjullien         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft/libft.h"
#include "so_long.h"
#include <stdio.h>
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

void	handle_error(char *msg)
{
	char	*tmp;

	// TODO destroy/free/clean everything
	tmp = ft_strjoin3("Error\n", msg, "\n");
	perror(tmp);
	free(tmp);
	exit(EXIT_FAILURE);
}
