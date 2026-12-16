/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gucakmak@student.42istanbul.com.tr         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 13:57:18 by gucakmak          #+#    #+#             */
/*   Updated: 2026/12/16 18:04:47 by gucakmak         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t	ft_strlen(char *s)
{
	size_t	i;

	i = 0;
	if (s == NULL)
		return (i);
	while (s[i] != '\0')
		i++;
	return (i);
}

char	*ft_strchr(char *s, int c)
{
	char	*p;

	p = s;
	if (s == NULL)
		return (s);
	while ((*p != '\0') && (*p != c))
		p++;
	if (*p != c)
		return (NULL);
	return (p);
}

void	cpy_str(char *p, char *s, size_t	*i)
{
	size_t	a;

	a = 0;
	if (s == NULL)
		return ;
	while (s[a] != '\0')
	{
		p[*i] = s[a];
		(*i)++;
		a++;
	}
}

char	*ft_strjoin(char *s1, char *s2)
{
	char	*p;
	size_t	i;
	size_t	total_len;

	if (s2 == NULL)
	{
		free(s1);
		return (NULL);
	}
	total_len = ft_strlen(s1) + ft_strlen(s2);
	p = malloc(total_len + 1);
	if (p == NULL)
	{
		free(s1);
		return (NULL);
	}
	i = 0;
	cpy_str(p, s1, &i);
	cpy_str(p, s2, &i);
	free(s1);
	p[i] = '\0';
	return (p);
}

char	*ft_free(char *a, char *b)
{
	free(a);
	free(b);
	return (NULL);
}
