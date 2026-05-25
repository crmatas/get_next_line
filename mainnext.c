/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mainnext.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crmatas- <crmatas-@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/23 18:40:18 by crmatas-          #+#    #+#             */
/*   Updated: 2026/05/25 16:36:54 by crmatas-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include "get_next_line.h"


int main(void)
{
	int fd = open("text.txt", O_RDONLY);
	char *line;

	line = get_next_line(fd);
	while (line != NULL)
	{
		printf("%s", line);
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
}
/*
int	main(void)
{
	int		fd;
	char	buffer[BUFFER_SIZE +1];
	int		bytes_read;

	fd = open("text.txt", O_RDONLY);
	if (fd == -1)
		return (1);
	bytes_read = 1;
	while (bytes_read > 0)
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if(bytes_read <= 0)
			break;
		buffer[bytes_read] = '\0';
		printf ("%s", buffer);
	}
	close (fd);
	return (0);
}*/
