/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: davinguy <davinguy@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/30 13:19:01 by davinguy          #+#    #+#             */
/*   Updated: 2026/11/18 22:37:05 by davinguy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static int	contains_newline(char *str)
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

static char	*reading_file(int fd, char *str, char *buffer)
{
	ssize_t	bytes_read;
	char	*temp;

	bytes_read = read(fd, buffer, BUFFER_SIZE);
	while (bytes_read > 0)
	{
		buffer[bytes_read] = '\0';
		temp = ft_strjoin(str, buffer);
		free(str);
		if (!temp)
			return (NULL);
		str = temp;
		if (contains_newline(str))
			return (str);
		bytes_read = read(fd, buffer, BUFFER_SIZE);
	}
	if (bytes_read < 0)
	{
		free(str);
		return (NULL);
	}
	return (str);
}

static char	*extract_line(char *str, char *rest)
{
	char	*line;

	if (!str)
	{
		rest[0] = '\0';
		return (NULL);
	}
	if (!str[0])
	{
		free(str);
		rest[0] = '\0';
		return (NULL);
	}
	if (!contains_newline(str))
	{
		rest[0] = '\0';
		return (str);
	}
	line = contain_line(str);
	if (line)
		contain_rest(rest, str);
	else
		rest[0] = '\0';
	free(str);
	return (line);
}

char	*get_next_line(int fd)
{
	static char	rest[BUFFER_SIZE];
	char		*str;
	char		*buffer;

	if (fd < 0 || BUFFER_SIZE <= 0 || read(fd, 0, 0) < 0)
		return (NULL);
	str = ft_strjoin("", rest);
	if (!str)
		return (NULL);
	if (!contains_newline(str))
	{
		buffer = malloc(BUFFER_SIZE + 1);
		if (!buffer)
		{
			free(str);
			return (NULL);
		}
		str = reading_file(fd, str, buffer);
		free(buffer);
	}
	return (extract_line(str, rest));
}

// #include <fcntl.h>
// #include <stdio.h>
//
// int main()
// {
// 	int	fd;
//
// 	fd = open("hello.txt", O_RDONLY);
// 	printf("%s" ,get_next_line(fd));
// 	printf("%s" ,get_next_line(fd));
// 	printf("%s" ,get_next_line(fd));
// 	printf("%s" ,get_next_line(fd));		printf("%s" ,get_next_line(fd));
// 	printf("%s" ,get_next_line(fd));
// 	printf("%s" ,get_next_line(fd));
// 	printf("%s" ,get_next_line(fd));
//
// 	// printf("%s" ,get_next_line(fd));
// 	// printf("%s" ,get_next_line(fd));
// 	// char *str = "hello ndad\0a";
// 	// char *rest = contain_rest(str);
// 	// printf("%s", rest);
// 	// get_next_line(fd);
// 	// get_next_line(fd);
// 	// get_next_line(fd);
// }
