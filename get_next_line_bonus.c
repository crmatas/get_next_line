/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crmatas- <crmatas-@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/25 19:09:03 by crmatas-          #+#    #+#             */
/*   Updated: 2026/05/28 00:42:00 by crmatas-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static char	*free_all(char *stash, char *buffer)
{
	free (stash);
	free (buffer);
	return (NULL);
}

static char	*read_store(int fd, char *stash)
{
	char	*buffer;
	char	*tmp;
	int		bytes_read;

	buffer = malloc(sizeof(char) * (BUFFER_SIZE + 1));
	if (!buffer)
		return (NULL);
	bytes_read = 1;
	while (!strchr_gnl(stash, '\n') && bytes_read > 0)
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read == -1)
			return (free_all(stash, buffer));
		buffer[bytes_read] = '\0';
		tmp = strjoin_gnl(stash, buffer);
		free (stash);
		if (!tmp)
			return (free_all(tmp, buffer));
		stash = tmp;
	}
	free (buffer);
	return (stash);
}

static char	*extract_line(char *stash)
{
	int		i;
	char	*line;
	char	*tmp;

	if (!stash || stash[0] == '\0')
		return (NULL);
	i = 0;
	while (stash[i] != '\n' && stash[i] != '\0')
		i++;
	if (stash[i] == '\n')
		i++;
	tmp = substr_gnl(stash, 0, i);
	if (!tmp)
		return (NULL);
	line = tmp;
	return (line);
}

static char	*save_rest(char *stash)
{
	char	*rest;
	int		i;
	char	*tmp;

	i = 0;
	while (stash[i] && stash[i] != '\n')
		i++;
	if (stash[i] == '\0')
	{
		free (stash);
		return (NULL);
	}
	i++;
	tmp = substr_gnl(stash, i, (strlen_gnl(stash) - i));
	free (stash);
	rest = tmp;
	if (!rest)
		return (NULL);
	return (rest);
}

char	*get_next_line(int fd)
{
	char		*line;
	static char	*stash[OPEN_MAX];

	if (fd < 0 || fd >= 1024 || BUFFER_SIZE <= 0)
		return (NULL);
	if (!stash[fd])
	{
		stash[fd] = malloc(1);
		if (!stash[fd])
			return (NULL);
		stash[fd][0] = '\0';
	}
	stash[fd] = read_store(fd, stash[fd]);
	if (!stash[fd])
		return (NULL);
	line = extract_line(stash[fd]);
	stash[fd] = save_rest(stash[fd]);
	return (line);
}
