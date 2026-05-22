/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crmatas- <crmatas-@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/19 15:36:36 by crmatas-          #+#    #+#             */
/*   Updated: 2026/05/22 19:37:11 by crmatas-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*substr_gnl(char *stash, int start, int size)
{
	char	*sub;
	int		stash_len;
	int		i;
	int		sublen;

	if (!stash)
		return (NULL);
	stash_len = strlen_gnl(stash);
	if (start >= stash_len || size == 0 || *stash == '\0')
		return (NULL);
	if (size >= stash_len - start)
		sublen = stash_len - start;
	else
		sublen = size;
	sub = malloc(sublen + 1);
	if (!sub)
		return (NULL);
	i = 0;
	while (i < sublen)
	{
		sub[i] = stash[start + i];
		i++;
	}
	sub[i] = '\0';
	return (sub);
}

char	*strjoin_gnl(char *s1, char *s2)
{
	char	*new_stash;
	int		len_s1;
	int		len_s2;

	if (!s1)
	{
		s1 = malloc(1);
		s1[0] = '\0';
	}
	if (!s1 || !s2)
		return (NULL);
	len_s1 = strlen_gnl(s1);
	len_s2 = strlen_gnl(s2);
	new_stash = malloc(sizeof(char) * (len_s1 + len_s2 + 1));
	if (!new_stash)
		return (NULL);
	strlcpy_gnl(new_stash, s1, (len_s1 + 1));
	strlcpy_gnl(new_stash + len_s1, s2, (len_s1 + len_s2 + 1));
	return (new_stash);
}//hacer free aqui en caso 

int	strlen_gnl(char *str)
{
	int	i;

	i = 0;
	while (str[i])
		i++;
	return (i);
}
int		strlcpy_gnl(char *s1, char *s2, int size)
{
	int	i;
	int	s_len;

	s_len = strlen_gnl(s2);
	if (size == 0)
		return (s_len);
	i = 0;
	while (s2[i] != '\0' && i < size - 1)
	{
		s1[i] = s2[i];
		i++;
	}
	s1[i] = '\0';
	return (s_len);
}

char	*strchr_gnl(char *s, int c)
{
	unsigned char	character;
	int				i;

	character = (unsigned char )c;
	i = 0;
	while (s[i] != '\0')
	{
		if ((unsigned char)s[i] == character)
			return ((char *)(s + i));
		i++;
	}
	if (character == '\0')
		return ((char *)(s + i));
	return (NULL);
}
//leemos, pasamos al buffer 
//acumulamos en la variable estatica
//verificamos si hay salto de linea (o chequeamos si lo hay)
//extraemos esa linea 
//guardamos el resto
//siguiente llamada
/*
char	*read(int fd)
{
	fd O_RDONLY
}*/