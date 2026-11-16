/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: davinguy <davinguy@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/30 13:19:01 by davinguy          #+#    #+#             */
/*   Updated: 2026/11/16 13:26:25 by davinguy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <stdio.h>

static void	*free_and_null(char *rest, char *line, char *buffer)
{
	free(buffer);
	free(rest);
	free(line);
	return (NULL);
}

static char	*line_or_null(char *rest, char *str)
{
	char	*line;

	line = contain_line(str);
	if (!line)
		return (free_and_null(NULL, line, NULL));
	contain_rest(rest, str);
	return (line);
}

static char	*reading_file(ssize_t bytes_read, char *buffer, char *rest, int fd)
{
	char	*line;
	char	str[BUFFER_SIZE + 1];
	char	*temp;

	while (bytes_read > 0)
	{
		buffer[bytes_read] = '\0';
		contain_rest(buffer, str);
		line = contain_line(buffer);
		if (!line)
			return (free_and_null(NULL, line, NULL));
		ft_strcat(str, line);
		free(line);
		if (contains_newline(str))
			return (line_or_null(rest, str));
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read == -1)
			return (NULL);
	}
	return (NULL);
}

static char	*extract_line(char *rest, int fd)
{
	char		*buffer;
	ssize_t		bytes_read;
	char		*line;
	char		*str;


	ft_strcpy(str, rest);
	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (NULL);
	if (contains_newline(str))
	{
		free(buffer);
		return (line_or_null(rest, str));
	}
	bytes_read = read(fd, buffer, BUFFER_SIZE);
	if (bytes_read == -1)
		return (free_and_null(NULL, NULL, buffer));
	line = reading_file(bytes_read, buffer, str, fd);
	free(buffer);
	if (line)
		return (line);
	if (str[0])
	{
		ft_strcpy(line, str);
		str[0] = '\0';
	}
	else
		line = NULL;
	return (line);
}

char	*get_next_line(int fd)
{
	static char	rest[BUFFER_SIZE];

	printf("%s\n", rest);
	if (fd < 0 || BUFFER_SIZE <= 0 || read(fd, 0, 0) < 0)
		return (NULL);
	return (extract_line(rest, fd));
}


#include <fcntl.h>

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
	get_next_line(fd);
	get_next_line(fd);
}
