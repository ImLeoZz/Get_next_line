/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lemille <lemille@student.42lyon.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 19:44:30 by lemille           #+#    #+#             */
/*   Updated: 2026/12/01 17:21:42 by lemille          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <stdlib.h>
#include <unistd.h>

static char	*ft_clean_remain(char *remain)
{
	char	*rest;
	int		temp;
	size_t	m;
	int		k;
	int		l;

	l = 0;
	m = 0;
	k = ft_get_newline(remain);
	if (remain[k] == '\n')
		k++;
	temp = k;
	while (remain[temp++])
		m++;
	rest = malloc(m + 1);
	if (!rest)
	{
		free(remain);
		return (NULL);
	}
	while (remain[k])
		rest[l++] = remain[k++];
	rest[l] = '\0';
	free(remain);
	return (rest);
}

static char	*ft_extract_line(char *remain)
{
	char	*line;
	size_t	k;

	k = 0;
	while (remain[k] && remain[k] != '\n')
		k++;
	if (remain[k] == '\n')
		k++;
	line = ft_strldup(remain, k);
	if (!line)
		return (NULL);
	return (line);
}

char	*get_next_line(int fd)
{
	static char		*remain;
	char			*dest;
	char			*temp;
	char			*line;
	int				k;

	k = 0;
	dest = malloc((BUFFER_SIZE) + 1);
	if (!dest)
	{
		free(remain);
		remain = NULL;
		return (NULL);
	}
	while (!ft_strchr(remain, '\n'))
	{
		k = read(fd, dest, BUFFER_SIZE);
		if (k < 0)
		{
			free(dest);
			free(remain);
			remain = NULL;
			return (NULL);
		}
		dest[k] = '\0';
		if (k == 0)
			break ;
		else
		{
			temp = ft_strjoin(remain, dest);
			free(remain);
			remain = temp;
			if (!remain)
			{
				free(dest);
				return (NULL);
			}
		}
	}
	free(dest);
	if (!remain || remain[0] == '\0')
	{
		free(remain);
		remain = NULL;
		return (NULL);
	}
	line = ft_extract_line(remain);
	if (!line)
	{
		free(remain);
		remain = NULL;
		return (NULL);
	}
	remain = ft_clean_remain(remain);
	if (!remain)
	{
		free(line);
		return (NULL);
	}
	return (line);
}
