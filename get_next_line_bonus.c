/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkoc <kkoc@student.42istanbul.com.tr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 20:15:02 by kkoc              #+#    #+#             */
/*   Updated: 2026/12/11 20:41:37 by kkoc             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static char	*read_to_stash(int fd, char *stash)
{
	char	*buf;
	ssize_t	bytes;

	buf = malloc((size_t)BUFFER_SIZE + 1);
	bytes = 1;
	if (!buf)
		bytes = -1;
	while (bytes > 0 && !gnl_strchr(stash, LINE_END))
	{
		bytes = read(fd, buf, BUFFER_SIZE);
		if (bytes < 0)
			break ;
		buf[bytes] = '\0';
		stash = gnl_strjoin(stash, buf);
		if (!stash)
			break ;
	}
	free(buf);
	if (bytes < 0)
	{
		free(stash);
		return (NULL);
	}
	return (stash);
}

static char	*extract_line(const char *stash)
{
	size_t	i;

	if (!stash[0])
		return (NULL);
	i = 0;
	while (stash[i] && stash[i] != LINE_END)
		i++;
	if (stash[i] == LINE_END)
		i++;
	return (gnl_substr(stash, 0, i));
}

static char	*trim_stash(char *stash)
{
	char	*rest;
	size_t	i;

	i = 0;
	while (stash[i] && stash[i] != LINE_END)
		i++;
	if (!stash[i] || !stash[i + 1])
	{
		free(stash);
		return (NULL);
	}
	rest = gnl_substr(stash, i + 1, gnl_strlen(stash) - i - 1);
	free(stash);
	return (rest);
}

char	*get_next_line(int fd)
{
	static char	*stash[FD_MAX];
	char		*line;

	if (fd < 0 || fd >= FD_MAX || BUFFER_SIZE <= 0)
		return (NULL);
	stash[fd] = read_to_stash(fd, stash[fd]);
	if (!stash[fd])
		return (NULL);
	line = extract_line(stash[fd]);
	if (!line)
	{
		free(stash[fd]);
		stash[fd] = NULL;
		return (NULL);
	}
	stash[fd] = trim_stash(stash[fd]);
	return (line);
}
