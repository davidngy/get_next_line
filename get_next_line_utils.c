/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: davinguy <davinguy@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 10:56:08 by davinguy          #+#    #+#             */
/*   Updated: 2026/11/15 21:22:28 by davinguy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t	ft_strlen(const char *s)
{
	size_t	count;

	count = 0;
	while (s[count] != '\0')
		count++;
	return (count);
}

size_t	ft_strlcpy(char *dst, const char *src, size_t size)
{
	size_t	i;
	int		count;

	i = 0;
	count = 0;
	while (size > 0 && i < size - 1 && src[i] != '\0')
	{
		dst[i] = src[i];
		i++;
	}
	if (size != 0)
		dst[i] = '\0';
	while (src[count] != '\0')
		count++;
	return (count);
}

char	*ft_strjoin(char const *s1, char const *s2)
{
	int		len;
	char	*str;
	int		i;
	int		j;

	i = 0;
	j = 0;
	if (s1 == NULL)
		s1 = "";
	len = ft_strlen(s1) + ft_strlen(s2);
	str = malloc(len + 1);
	if (str == NULL)
		return (NULL);
	while (s1[i] != '\0')
	{
		str[i] = s1[i];
		i++;
	}
	while (s2[j] != '\0')
		str[i++] = s2[j++];
	str[i] = '\0';
	return (str);
}

char	*contain_rest(char *buffer)
{
	int		i;
	int		j;
	char	*rest;

	j = 0;
	i = 0;
	while (buffer[i] && buffer[i] != '\n')
		i++;
	if (buffer[i] != '\n')
		return (NULL);
	rest = malloc(ft_strlen(&buffer[i + 1]) + 1);
	if (!rest)
		return (NULL);
	while (buffer[i + 1] != '\0')
		rest[j++] = buffer[++i];
	rest[j] = '\0';
	return (rest);
}

char	*contain_line(char *str)
{
	int		i;
	int		j;
	char	*rest;

	j = 0;
	i = 0;
	while (str[i] && str[i] != '\n')
		i++;
	rest = malloc(i + 2);
	if (!rest)
		return (NULL);
	while (str[j] != '\0' && str[j] != '\n')
	{
		rest[j] = str[j];
		j++;
	}
	if (str[j] == '\n')
	{
		rest[j] = '\n';
		j++;
	}
	rest[j] = '\0';
	return (rest);
}

int	contains_newline(char *str)
{
	int	i;

	i = 0;
	while (str && str[i])
	{
		if (str[i] == '\n')
			return (1);
		i++;
	}
	return (0);
}
