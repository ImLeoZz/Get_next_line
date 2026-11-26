/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lemille <lemille@student.42lyon.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 19:44:30 by lemille           #+#    #+#             */
/*   Updated: 2026/11/26 09:37:27 by lemille          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <stdlib.h>
#include <unistd.h>

char	*get_next_line(int fd)
{
	static char	*remain;
	char		*dest;
	size_t		k;

	k = 0;
	dest = malloc((BUFFER_SIZE) + 1);
	if (!dest)
		return (NULL);
	while (ft_strchr(remain, '\n'))
	{
		//blud
	}
	return (dest);
}
