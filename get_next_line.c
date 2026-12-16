/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkoc <kkoc@student.42istanbul.com.tr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 16:55:41 by kkoc              #+#    #+#             */
/*   Updated: 2026/12/16 17:33:49 by kkoc             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*read_file(int fd, char *remaining)
{
	char	*buffer;
	char	*temp;
	int		byte_count;

	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (free(remaining), NULL);
	byte_count = 1;
	while (!ft_strchr(remaining, '\n') && byte_count > 0)
	{
		byte_count = read(fd, buffer, BUFFER_SIZE);
		if (byte_count < 0)
			return (free(buffer), free(remaining), NULL);
		buffer[byte_count] = '\0';
		temp = ft_strjoin(remaining, buffer);
		if (!temp)
			return (free(buffer), free(remaining), NULL);
		free (remaining);
		remaining = temp;
	}
	free(buffer);
	return (remaining);
}

static char	*get_line(char *remaining)
{
	int	i;

	i = 0;
	while (remaining[i] && remaining[i] != '\n')
		i++;
	if (remaining[i] == '\n')
		i++;
	return (ft_substr(remaining, 0, i));
}

static char	*update_remaining(char *remaining)
{
	int		i;
	char	*new_remaining;

	i = 0;
	while (remaining[i] && remaining[i] != '\n')
		i++;
	if (!remaining[i])
		return (free(remaining), NULL);
	new_remaining = ft_strdup(remaining + i + 1);
	free(remaining);
	if (!new_remaining || !new_remaining[0])
		return (free(new_remaining), NULL);
	return (new_remaining);
}

char	*get_next_line(int fd)
{
	static char	*remaining;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	if (!remaining)
		remaining = ft_strdup("");
	if (!remaining)
		return (NULL);
	remaining = read_file(fd, remaining);
	if (!remaining || !remaining[0])
		return (free(remaining), remaining = NULL, NULL);
	line = get_line(remaining);
	if (!line)
		return (free(remaining), remaining = NULL, NULL);
	remaining = update_remaining(remaining);
	return (line);
}
