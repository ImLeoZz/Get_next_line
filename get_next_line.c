/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lemille <lemille@student.42lyon.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 19:44:30 by lemille           #+#    #+#             */
/*   Updated: 2026/11/27 12:11:47 by lemille          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <stdlib.h>
#include <unistd.h>

char	*get_next_line(int fd)
{
	static char		*remain;
	char			*dest;
	int				k;

	k = 0;
	dest = malloc((BUFFER_SIZE) + 1);
	if (!dest)
		return (NULL);
	while (!ft_strchr(remain, '\n'))
	{
		k = read(fd, dest, BUFFER_SIZE);
		dest[k] = '\0';
		if (k < 0)
			break ;
		else if (k == 0)
			break ;
		else
			break ;
	}
	free(dest);
	return (dest);
}
