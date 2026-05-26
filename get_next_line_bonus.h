/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crmatas- <crmatas-@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/25 19:02:32 by crmatas-          #+#    #+#             */
/*   Updated: 2026/05/26 19:07:02 by crmatas-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 10
# endif

# ifndef OPEN_MAX
#  define OPEN_MAX 1024
# endif

# include <unistd.h>
# include <fcntl.h>
# include <stdio.h>
# include <stdlib.h>

char	*strchr_gnl(char *s, int c);
int		strlcpy_gnl(char *s1, char *s2, int size);
int		strlen_gnl(char *str);
char	*strjoin_gnl(char *stash, char *buffer);
char	*substr_gnl(char *stash, int start, int size);
char	*get_next_line(int fd);

#endif