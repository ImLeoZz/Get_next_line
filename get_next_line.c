/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lemille <lemille@student.42lyon.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 19:44:30 by lemille           #+#    #+#             */
/*   Updated: 2026/12/02 18:05:11 by lemille          ###   ########lyon.fr   */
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

static char	*ft_read_loop(int fd, char *remain)
{
	char	*dest;
	char	*temp;
	int		k;

	dest = malloc((BUFFER_SIZE) + 1);
	if (!dest)
		return (free(remain), NULL);
	while (!ft_strchr(remain, '\n'))
	{
		k = read(fd, dest, BUFFER_SIZE);
		if (k < 0)
			return (free(dest), free(remain), NULL);
		dest[k] = '\0';
		if (k == 0)
			break ;
		temp = ft_strjoin(remain, dest);
		free(remain);
		remain = temp;
		if (!remain)
			return (free(dest), NULL);
	}
	free(dest);
	return (remain);
}

static char	*ft_finish(char **remain)
{
	char	*line;

	if (!*remain || (*remain)[0] == '\0')
	{
		free(*remain);
		*remain = NULL;
		return (NULL);
	}
	line = ft_extract_line(*remain);
	if (!line)
	{
		free(*remain);
		*remain = NULL;
		return (NULL);
	}
	*remain = ft_clean_remain(*remain);
	if (!*remain)
	{
		free(line);
		return (NULL);
	}
	return (line);
}

char	*get_next_line(int fd)
{
	static char	*remain;

	remain = ft_read_loop(fd, remain);
	return (ft_finish(&remain));
}
