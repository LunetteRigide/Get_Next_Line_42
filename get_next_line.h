/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edevinas <edevinas@student.42angouleme.fr>     +#+  +:+       +#+    */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/04 15:48:30 by edevinas          #+#    #+#             */
/*   Updated: 2026/11/04 15:48:30 by edevinas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

# include <stdlib.h>
# include <unistd.h>

size_t	my_strlen(const char *str);
char	*my_strchr(const char *str, int c);
char	*my_substr(char const *str, size_t start, size_t len);
char	*my_strcpy(char *dest, const char *src);
char	*my_strjoin(char *s1, const char *s2);

char	*get_next_line(int fd);

#endif
