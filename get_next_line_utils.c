/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lemille <lemille@student.42lyon.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 08:40:38 by lemille           #+#    #+#             */
/*   Updated: 2026/11/27 16:50:33 by lemille          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>

size_t	ft_get_newline(const char *s)
{
	size_t	k;

	k = 0;
	while (s[k] && s[k] != '\n')
		k++;
	return (k);
}

char	*ft_strchr(const char *s, int c)
{
	char	*str;

	str = (char *)s;
	if (!s)
		return (0);
	while (*str)
	{
		if (*str == (char)c)
			return (str);
		str++;
	}
	if ((char)c == '\0')
		return (str);
	return (0);
}

char	*get_next_line(int fd)
{
	static char		*remain;
	char			*dest;
	char			*temp;
	int				k;

	k = 0;
	dest = malloc((BUFFER_SIZE) + 1);
	if (!dest)
		return (NULL);
	while (!ft_strchr(remain, '\n'))
	{
		k = read(fd, dest, BUFFER_SIZE);
		if (k < 0)
		{
			free(dest);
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
		}
	}
	return (dest);
}
