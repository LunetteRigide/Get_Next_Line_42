/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edevinas <edevinas@student.42angouleme.fr>     +#+  +:+       +#+    */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/07 17:07:58 by edevinas          #+#    #+#             */
/*   Updated: 2026/11/07 17:07:58 by edevinas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static char	*free_both(char *s1, char *s2)
{
	free(s1);
	free(s2);
	return (NULL);
}

static char	*fill_stash(int fd, char *stash)
{
	char	*buffer;
	ssize_t	bytes;

	buffer = malloc(BUFFER_SIZE + 1);
	if (buffer == NULL)
		return (free_both(stash, NULL));
	bytes = 1;
	while (bytes > 0 && my_strchr(stash, '\n') == NULL)
	{
		bytes = read(fd, buffer, BUFFER_SIZE);
		if (bytes < 0)
			return (free_both(buffer, stash));
		buffer[bytes] = '\0';
		stash = my_strjoin(stash, buffer);
		if (stash == NULL)
			return (free_both(buffer, NULL));
	}
	free(buffer);
	return (stash);
}

static char	*extract_line(const char *stash)
{
	char	*next;
	size_t	len;

	if (stash == NULL || stash[0] == '\0')
		return (NULL);
	next = my_strchr(stash, '\n');
	if (next != NULL)
		len = (next - stash) + 1;
	else
		len = my_strlen(stash);
	return (my_substr(stash, 0, len));
}

static char	*update_stash(char *stash)
{
	char	*next;
	char	*new;

	if (stash == NULL)
		return (NULL);
	next = my_strchr(stash, '\n');
	if (!next)
	{
		free(stash);
		return (NULL);
	}
	else
		new = my_substr(stash, (next + 1) - stash, my_strlen(stash));
	free(stash);
	return (new);
}

char	*get_next_line(int fd)
{
	static char	*stash[FD_LIMIT];
	char		*return_line;

	if (fd < 0 || BUFFER_SIZE <= 0 || fd >= FD_LIMIT)
		return (NULL);
	stash[fd] = fill_stash(fd, stash[fd]);
	return_line = extract_line(stash[fd]);
	if (return_line == NULL)
	{
		free(stash[fd]);
		stash[fd] = NULL;
		return (NULL);
	}
	stash[fd] = update_stash(stash[fd]);
	return (return_line);
}
