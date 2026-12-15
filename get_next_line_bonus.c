/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-guer <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 21:27:28 by ael-guer          #+#    #+#             */
/*   Updated: 2026/11/24 21:27:36 by ael-guer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

char	*to_new(char *str, char *buffer)
{
	int		i;
	char	*s;

	i = 0;
	free(buffer);
	while (str[i] != '\n' && str[i])
		i++;
	if (str[i] == '\n')
		i++;
	s = malloc((i + 1) * sizeof(char));
	if (!s)
		return (NULL);
	i = 0;
	while (str[i] && str[i] != '\n')
	{
		s[i] = str[i];
		i++;
	}
	if (str[i] == '\n')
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
	static char	*chunk[1024];
	int			bytes_read;

	char *(buffer), *(str);
	if (fd < 0 || fd >= 1024 || BUFFER_SIZE < 1)
		return (NULL);
	buffer = malloc((size_t)BUFFER_SIZE + 1);
	if (!buffer)
		return (ft_free(&chunk[fd], NULL));
	bytes_read = 1;
	while (!is_newline(chunk[fd]) && bytes_read)
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read < 0)
			return (ft_free(&chunk[fd], buffer));
		buffer[bytes_read] = '\0';
		chunk[fd] = ft_strjoin(chunk[fd], buffer);
		if (!chunk[fd])
			return (free(buffer), NULL);
	}
	str = to_new(chunk[fd], buffer);
	if (!str || !*str)
		return (ft_free(&chunk[fd], str));
	chunk[fd] = after_new(chunk[fd]);
	return (str);
}
