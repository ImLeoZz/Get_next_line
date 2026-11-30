/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lemille <lemille@student.42lyon.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 08:39:44 by lemille           #+#    #+#             */
/*   Updated: 2026/11/30 08:57:55 by lemille          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# include <stddef.h>

// Main Function
char	*get_next_line(int fd);

// Utility
char	*ft_strjoin(char const *s1, char const *s2);
char	*ft_strldup(const char *src, size_t size);
char	*ft_strchr(const char *s, int c);
size_t	ft_get_newline(const char *s);

#endif
