/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crmatas- <crmatas-@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/15 16:46:00 by crmatas-          #+#    #+#             */
/*   Updated: 2026/05/20 14:35:28 by crmatas-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 10
# endif


# include <unistd.h>
# include <fcntl.h>
# include <stdio.h>
# include <stdlib.h>

char	*get_next_line(int fd);
char	*read_store(int fd, char *bank);
char	*strchr_gnl(char *s, int c);
int		strlcpy_gnl(char *s1, char *s2, int size);
int		strlen_gnl(char *str);
char	*strjoin_gnl(char *bank, char *buffer);
//void	print(char *bank);

#endif