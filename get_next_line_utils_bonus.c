/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-guer <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 21:28:39 by ael-guer          #+#    #+#             */
/*   Updated: 2026/11/24 21:28:40 by ael-guer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

int	is_newline(char *str)
{
	if (!str)
		return (0);
	while (*str)
	{
		if (*str == '\n')
			return (1);
		str++;
	}
	return (0);
}

int	ft_strlen(char *str)
{
	int	i;

	i = 0;
	if (!str)
		return (0);
	while (str[i])
		i++;
	return (i);
}

char	*ft_strjoin(char *chunck, char *buffer)
{
	char	*str;
	char	*tmp;

	int (size), (i);
	i = 0;
	size = ft_strlen(chunck) + ft_strlen(buffer);
	str = malloc((size + 1) * sizeof(char));
	tmp = chunck;
	if (!str)
		return (free(tmp), NULL);
	if (chunck)
	{
		while (*chunck)
			str[i++] = *chunck++;
	}
	if (buffer)
	{
		while (*buffer)
			str[i++] = *buffer++;
	}
	str[i] = '\0';
	free(tmp);
	return (str);
}

char	*ft_strchr(const char *s, int c)
{
	if (!s)
		return (NULL);
	while (*s)
	{
		if ((unsigned char)*s == (unsigned char)c)
			return ((char *)s);
		s++;
	}
	if ((unsigned char)*s == (unsigned char)c)
		return ((char *)s);
	return (NULL);
}
