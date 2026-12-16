/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gucakmak@student.42istanbul.com.tr         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 13:57:28 by gucakmak          #+#    #+#             */
/*   Updated: 2026/12/16 18:04:45 by gucakmak         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*gnl_first_part(char *stash)
{
	char	*a;
	char	*new;
	size_t	len;
	size_t	i;

	if (stash == NULL)
		return (NULL);
	a = ft_strchr(stash, '\n');
	if (a == NULL)
		len = ft_strlen(stash);
	else
		len = a - stash + 1;
	new = (char *) malloc((len + 1) * sizeof(char));
	if (new == NULL)
		return (NULL);
	i = 0;
	while (i < len)
	{
		new[i] = stash[i];
		i++;
	}
	new[len] = '\0';
	return (new);
}

char	*gnl_second_part(char *stash, char *new)
{
	size_t	len;
	char	*next;
	size_t	i;

	len = ft_strlen(stash) - ft_strlen(new);
	if (len == 0)
	{
		free(stash);
		return (NULL);
	}
	next = (char *) malloc((len + 1) * sizeof(char));
	if (next == NULL)
	{
		free(stash);
		return (NULL);
	}
	i = 0;
	cpy_str(next, stash + ft_strlen(new), &i);
	next[i] = '\0';
	free(stash);
	return (next);
}

char	*gnl_read(int fd, char *stash)
{
	char	*temp;
	ssize_t	n;

	n = 1;
	temp = malloc(BUFFER_SIZE + 1);
	if (temp == NULL)
		return (ft_free(stash, NULL));
	while ((ft_strchr(stash, '\n') == NULL) && (n > 0))
	{
		n = read(fd, temp, BUFFER_SIZE);
		if (n == -1)
			return (ft_free(temp, stash));
		temp[n] = '\0';
		stash = ft_strjoin(stash, temp);
		if (stash == NULL)
			return (ft_free(temp, NULL));
	}
	free(temp);
	return (stash);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;
	size_t		rest;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	stash = gnl_read(fd, stash);
	if (stash == NULL || stash[0] == '\0')
	{
		free(stash);
		stash = NULL;
		return (NULL);
	}
	line = gnl_first_part(stash);
	if (line == NULL)
	{
		free(stash);
		stash = NULL;
		return (NULL);
	}
	rest = ft_strlen(stash) - ft_strlen(line);
	stash = gnl_second_part(stash, line);
	if (stash == NULL && rest > 0)
		return (ft_free(line, NULL));
	return (line);
}
