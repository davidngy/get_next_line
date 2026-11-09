/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: davinguy <davinguy@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/30 13:19:01 by davinguy          #+#    #+#             */
/*   Updated: 2026/11/09 13:14:35 by davinguy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

char	*get_next_line(int fd)
{
	char		buffer[BUFFER_SIZE + 1];
	ssize_t		bytes_read;
	static char	*str;
	char		*line;
	char		*rest;
	char		*temp;

	if (str && contains_newline(str))
	{
		line = contain_line(str);
		temp = contain_rest(str);
		free(str);
		str = temp;
		return (line);
	}
	bytes_read = read(fd, buffer, BUFFER_SIZE);
	int iteration = 0;
	while (bytes_read > 0)
	{
		buffer[bytes_read] = '\0';
		rest = contain_rest(buffer);
		line = contain_line(buffer);
		if (!str)
		{
			str = ft_strjoin("", line);
			free(line);
		}
		else
		{
			temp = ft_strjoin(str, line);
			free(line);
			free(str);
			str = temp;
		}
		if (contains_newline(str))
		{
			line = str;
			str = rest;
			return (line);
		}
		free(rest);
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		// printf("iteration: %d\n", iteration);
		iteration++;
	}
	line = str;
	str = NULL;
	return (line);
}
int main()
{
	int	fd;

	fd = open("hello.txt", O_RDONLY);
	printf("%s" ,get_next_line(fd));
	printf("%s" ,get_next_line(fd));
	printf("%s" ,get_next_line(fd));
	printf("%s" ,get_next_line(fd));
	// printf("%s" ,get_next_line(fd));
	// printf("%s" ,get_next_line(fd));
	// char *str = "hello ndad\0a";
	// char *rest = contain_rest(str);
	// printf("%s", rest);
	// get_next_line(fd);
	// get_next_line(fd);
	// get_next_line(fd);
}