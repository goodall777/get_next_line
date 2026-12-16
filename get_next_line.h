/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gucakmak@student.42istanbul.com.tr         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 15:31:57 by gucakmak          #+#    #+#             */
/*   Updated: 2026/12/16 18:04:49 by gucakmak         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# include <unistd.h>
# include <stdlib.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

size_t	ft_strlen(char *s);
char	*ft_strchr(char *s, int c);
void	cpy_str(char *p, char *s, size_t *i);
char	*ft_strjoin(char *s1, char *s2);
char	*ft_free(char *a, char *b);
char	*gnl_first_part(char *s);
char	*gnl_second_part(char *s, char *line);
char	*gnl_read(int fd, char *stash);
char	*get_next_line(int fd);

#endif
