/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edevinas <edevinas@student.42angouleme.fr>     +#+  +:+       +#+    */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/07 17:09:07 by edevinas          #+#    #+#             */
/*   Updated: 2026/11/07 17:09:07 by edevinas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

size_t	my_strlen(const char *str)
{
	size_t	i;

	i = 0;
	if (str == NULL)
		return (0);
	while (str[i] != '\0')
	{
		i++;
	}
	return (i);
}

char	*my_strchr(const char *str, int c)
{
	if (str == NULL)
		return (NULL);
	while (*str != '\0')
	{
		if (*str == (char)c)
			return ((char *) str);
		str++;
	}
	if ((char)c == '\0')
	{
		return ((char *) str);
	}
	return (NULL);
}

char	*my_substr(const char *str, size_t start, size_t len)
{
	size_t	i;
	size_t	size;
	char	*alloc;

	if (str == NULL)
		return (NULL);
	size = my_strlen(str);
	if (start >= size)
		len = 0;
	else if (len > size - start)
		len = size - start;
	alloc = malloc((len + 1) * sizeof(char));
	if (alloc == NULL)
		return (NULL);
	i = 0;
	while (i < len)
	{
		alloc[i] = str[start + i];
		i++;
	}
	alloc[len] = '\0';
	return (alloc);
}

char	*my_strcpy(char *dest, const char *src)
{
	size_t	i;

	i = 0;
	if (src == NULL)
		return (dest);
	while (src[i] != '\0')
	{
		dest[i] = src[i];
		i++;
	}
	dest[i] = src[i];
	return (dest);
}

char	*my_strjoin(char *s1, const char *s2)
{
	char	*alloc;
	size_t	len1;
	size_t	len2;

	len2 = my_strlen(s2);
	len1 = my_strlen(s1);
	alloc = malloc((len1 + len2 + 1) * sizeof(char));
	if (alloc == NULL)
	{
		free(s1);
		return (NULL);
	}
	my_strcpy(alloc, s1);
	my_strcpy(alloc + len1, s2);
	alloc[len1 + len2] = '\0';
	free(s1);
	return (alloc);
}
