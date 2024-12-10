/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   xpm_generate_utils.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kjullien <kjullien@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/10 22:53:05 by kjullien          #+#    #+#             */
/*   Updated: 2024/12/10 22:59:27 by kjullien         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft/libft.h"
#include "so_long.h"
#include <stddef.h>
#include <stdlib.h>
#include <unistd.h>

void	xpm_write_check(int fd, char *str, int shouldFree)
{
	size_t len;
	int write_ret;

	len = ft_strlen(str);
	write_ret = write(fd, str, len);
	if (shouldFree)
		free(str);
	if (write_ret == -1)
		handle_error("Failed to write .xpm file...");
}