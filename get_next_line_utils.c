/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lemille <lemille@student.42lyon.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 08:40:38 by lemille           #+#    #+#             */
/*   Updated: 2026/11/30 11:41:58 by lemille          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>

char	*ft_strldup(const char *src, size_t size)
{
	char	*dest;
	size_t	k;
	size_t	l;

	l = 0;
	k = 0;
	if (size == 0)
		return (NULL);
	dest = malloc(size + 1);
	if (!dest)
		return (NULL);
	while (k < size && *src)
	{
		dest[l++] = *src++;
		k++;
	}
	dest[l] = '\0';
	return (dest);
}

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

char	*ft_strjoin(char const *s1, char const *s2)
{
	size_t	dest_len;
	size_t	s1_len;
	size_t	s2_len;
	char	*dest;
	size_t	k;

	k = -1;
	s1_len = 0;
	s2_len = 0;
	while (s1 != NULL && s1[s1_len])
		s1_len++;
	while (s2[s2_len])
		s2_len++;
	dest_len = s1_len + s2_len + 1;
	dest = malloc(dest_len);
	if (!dest)
		return (NULL);
	while (++k < s1_len)
		dest[k] = s1[k];
	s2_len = 0;
	while (k < dest_len && s2[s2_len])
		dest[k++] = s2[s2_len++];
	dest[k] = '\0';
	return (dest);
}
