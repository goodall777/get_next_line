/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gucakmak@student.42istanbul.com.tr         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 13:57:28 by gucakmak          #+#    #+#             */
/*   Updated: 2026/12/14 18:40:50 by gucakmak         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*gnl_first_part(char *stash)
{
	char	*a;
	char	*new;
	size_t	len;
	size_t	i;

	if (s == NULL)
		return (NULL);
	a = ft_strchr(s, '\n');
	if (a == NULL)
		len = ft_strlen(s);
	else
		len = a - s + 1;
	new = (char *) malloc((len + 1) * sizeof(char));
	if (new == NULL)
		return (NULL);
	i = 0;
	while (i < len)
	{
		new[i] = s[i];
		i++;
	}
	new[len] = '\0';
	return (new);
}

char	*gnl_second_part(char *s, char *new)
{
	size_t	len;
	char	*next;
	size_t	i;

	len = ft_strlen(s) - ft_strlen(new);
	if (len == 0)
	{
		free(s);
		return (NULL);
	}
	next = (char *) malloc((len + 1) * sizeof(char));
	if (next == NULL)
	{
		free(s);
		return (NULL);
	}
	i = 0;
	cpy_str(next, s + ft_strlen(new), &i);
	next[i] = '\0';
	free(s);
	return (next);
}
char	*get_next_line(int fd)
{
	static char	*stash;
	char	*line;
	size_t	i;

	if ((fd < 0) || (BUFFER_SIZE <= 0))
		return (NULL);
	line = gnl_first_part(stash);
	stash = gnl_second_part(stash, line);
	while (ft_strchr(stash, '\n'))
	{
		line = gnl_first_part(stash);
		stash = gnl_second_part(stash, line);
	}
}
