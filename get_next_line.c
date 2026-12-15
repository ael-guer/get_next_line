/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-guer <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 19:53:32 by ael-guer          #+#    #+#             */
/*   Updated: 2026/11/24 21:29:49 by ael-guer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <stdlib.h>

char	*to_new(char *chunk, char *buffer)
{
	int		i;
	char	*s;

	i = 0;
	free(buffer);
	while (chunk[i] != '\n' && chunk[i])
		i++;
	if (chunk[i] == '\n')
		i++;
	s = malloc((i + 1) * sizeof(char));
	if (!s)
		return (NULL);
	i = 0;
	while (chunk[i] && chunk[i] != '\n')
	{
		s[i] = chunk[i];
		i++;
	}
	if (chunk[i] == '\n')
		s[i++] = '\n';
	s[i] = '\0';
	return (s);
}

char	*ft_free(char **chunk, char *buffer)
{
	free(buffer);
	free(*chunk);
	*chunk = NULL;
	return (NULL);
}

char	*after_new(char *chunk)
{
	char	*tmp;

	tmp = chunk;
	chunk = ft_strchr(chunk, '\n');
	if (chunk && *(chunk + 1))
		chunk = ft_strjoin(NULL, chunk + 1);
	else
		chunk = NULL;
	free(tmp);
	return (chunk);
}

char	*get_next_line(int fd)
{
	static char	*chunk;
	int			bytes_read;

	char *(buffer), *(str);
	if (fd < 0 || BUFFER_SIZE < 1)
		return (NULL);
	buffer = malloc((size_t)BUFFER_SIZE + 1);
	if (!buffer)
		return (ft_free(&chunk, NULL));
	bytes_read = 1;
	while (!is_newline(chunk) && bytes_read)
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read < 0)
			return (ft_free(&chunk, buffer));
		buffer[bytes_read] = '\0';
		chunk = ft_strjoin(chunk, buffer);
		if (!chunk)
			return (free(buffer), NULL);
	}
	str = to_new(chunk, buffer);
	if (!str || !*str)
		return (ft_free(&chunk, str));
	chunk = after_new(chunk);
	return (str);
}
