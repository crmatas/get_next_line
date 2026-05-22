/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crmatas- <crmatas-@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/15 16:49:24 by crmatas-          #+#    #+#             */
/*   Updated: 2026/05/22 19:38:35 by crmatas-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*get_next_line(int fd)
{
	char	*line;
	static char	*stash;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	stash = read_store(fd, stash);
	if (!stash)
		return (NULL);
	line = extract_line(stash);
	stash = save_rest(stash);
	return(line);
}
char	*read_store(int fd, char *stash)
{
	char	*buffer;
	char	*tmp;
	int		bytes_read;

	if (!stash)
	{
		stash = malloc(1);
			if (!stash)
				return (NULL);
		stash[0] = '\0';
	}
	buffer = malloc(sizeof(char) * (BUFFER_SIZE + 1));
	if (!buffer)
		return (NULL);
	bytes_read = 1;
	while (!strchr_gnl(stash, '\n') && bytes_read > 0)
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE); //si da -1 es por que hubo error de lectura
		if (bytes_read == -1)
		{
			free (buffer);
			free (stash);
			return (NULL);
		}
		buffer[bytes_read] = '\0';
		tmp = strjoin_gnl(stash, buffer); //if returns a new malloc and dont free stash, leaks.
		free (stash); //libero stash
		if (!tmp)
		{
			free (buffer);
			return (NULL);
		}
		stash = tmp;
	}
	free (buffer);
	return (stash);
}

char	*extract_line(char *stash)
{
	int		i;
	char	*line;
	
	if (!stash || stash[0] == '\0')
		return (NULL);
	i = 0;
	while (stash[i] != '\n' && stash[i] != '\0')
		i++;
	if (stash[i] == '\n')
		i++;
	line = substr_gnl(stash ,0 , i);
	if (!line)
		return (NULL);
	return (line);
}

char	*save_rest(char *stash)
{
	char	*rest;
	int		i;

	i = 0;
	while (stash[i]  && stash[i] != '\0')
		i++;
	if (stash[i] == '\0')
	{
		free (stash);
		return (NULL);
	}
	i++;
	rest = substr_gnl(stash, i, (strlen(stash) - i));
	free (stash);
	if (!rest)
		return (NULL);
	return (rest);
}

void	print(char *stash)
{
	printf("%s", stash);
}

int	main(void)
{
	int		fd;
	char	*buffer;
	int		bytes_read;

	fd = open("text.txt", O_RDONLY);
	if (fd == -1)
		return (1);
	buffer = get_next_line(fd);
	// print (buffer);
	free (buffer);
	close (fd);
	return (0);
}

//para mi main fd = open(file, O_RDONLY);
//leer un archivo completo 
//y que lo imprima
