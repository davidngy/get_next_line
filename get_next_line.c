/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: david <david@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/30 13:19:01 by davinguy          #+#    #+#             */
/*   Updated: 2026/11/08 20:58:22 by david            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

size_t	ft_strlen(const char *s)
{
	size_t	count;
	count = 0;
	while (s[count] != '\0')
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
	{
		str[i] = s2[j];
		i++;
		j++;
	}
	str[i] = '\0';
	return (str);
}

char	*contain_rest(char *buffer)
{
	int		i;
	int		j;
	char *rest;

	j = 0;
	i = 0;
	while (buffer[i] && buffer[i] != '\n')
		i++;
	if(buffer[i] != '\n')
		return (NULL);
	rest = malloc(ft_strlen(&buffer[i]) + 1);
	if (!rest)
		return (NULL);

	while(buffer[i + 1] != '\0')
		rest[j++] = buffer[++i];
	
	rest[j] = '\0';
	return (rest);
}

char	*contain_line(char *str)
{
	int		i;
	int		j;
	char *rest;

	j = 0;
	i = 0;
	while (str[i] && str[i] != '\n')
		i++;
	rest = malloc(i - j + 1);
	if (!rest)
		return (NULL);
	while(str[j] != '\0' && str[j] != '\n')
	{
		rest[j] = str[j];
		j++;
	}
	if(str[j] == '\n')
	{
		rest[j] = '\n';
		j++;
	}
	rest[j] = '\0';
	return (rest);
}

char	*get_next_line(int fd)
{
	char		buffer[BUFFER_SIZE + 1];
	ssize_t		bytes_read;
	static char	*str;
	char		*line;
	char		*rest;
	
	if (!str)
		str = "";
	bytes_read = read(fd, buffer, BUFFER_SIZE);
	while (bytes_read > 0)
	{
		buffer[bytes_read] = '\0';
		line = contain_line(buffer);
		rest = contain_rest(buffer);
		str = ft_strjoin(str, line);
		if (rest)
		{
			line = str;
			str = rest;
			return (line);
		}
		bytes_read = read(fd, buffer, BUFFER_SIZE);
	}
	return line;
}
int main()
{
	int	fd;

	fd = open("hello.txt", O_RDONLY);
	// printf("%s" ,get_next_line(fd));
	// printf("%s" ,get_next_line(fd));
	// printf("%s" ,get_next_line(fd));
	// printf("%s" ,get_next_line(fd));
	// printf("%s" ,get_next_line(fd));
	// printf("%s" ,get_next_line(fd));
	// char *str = "hello ndad\0a";
	// char *rest = contain_rest(str);
	// printf("%s", rest);
	get_next_line(fd);
	// get_next_line(fd);
	// get_next_line(fd);
}