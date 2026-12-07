/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gucakmak <gucakmak@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 13:57:28 by gucakmak          #+#    #+#             */
/*   Updated: 2026/12/07 19:02:31 by gucakmak         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*gnl_first_part(char *s)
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

char	*gnl_second_part(char *s)
{
	char	*a;
	size_t	len;
	char	*next;
	size_t	i;

	a = ft_strchr(s, '\n');
	if (a == NULL)
		len = ft_strlen(s);
	else
		len = (a + 1) - s;
	next = (char *) malloc(len * sizeof(char));
	if (next == NULL)
		return (NULL);
	i = len;
	cpy_str(next, s, &i);
	return (next);
}