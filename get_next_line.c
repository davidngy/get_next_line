/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: davinguy <davinguy@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/30 13:19:01 by davinguy          #+#    #+#             */
/*   Updated: 2026/11/10 16:19:33 by davinguy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static void	*free_and_null(char *rest, char *line, char *buffer, char **str)
{
	free(buffer);
	free(rest);
	free(line);
	free(*str);
	*str = NULL;
	return (NULL);
}

static char	*line_or_null(char **str, char *rest)
{
	char	*temp;
	char	*line;

	line = contain_line(*str);
	if (rest)
		temp = rest;
	else
		temp = contain_rest(*str);
	if (!line || (!temp && contains_newline(*str)))
		return (free_and_null(temp, line, NULL, str));
	free(*str);
	*str = temp;
	return (line);
}

static char	*reading_file(ssize_t bytes_read, char *buffer, char **str, int fd)
{
	char	*line;
	char	*rest;
	char	*temp;

	while (bytes_read > 0)
	{
		buffer[bytes_read] = '\0';
		rest = contain_rest(buffer);
		line = contain_line(buffer);
		if (!line || (!rest && contains_newline(buffer)))
			return (free_and_null(rest, line, NULL, str));
		temp = ft_strjoin(*str, line);
		if (!temp)
			return (free_and_null(rest, line, NULL, str));
		free(*str);
		*str = temp;
		free(line);
		if (contains_newline(*str))
			return (line_or_null(str, rest));
		free(rest);
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read == -1)
			return (free_and_null(NULL, NULL, NULL, str));
	}
	return (NULL);
}

static char	*extract_line(char **str, int fd)
{
	char		*buffer;
	ssize_t		bytes_read;
	char		*line;

	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (free_and_null(NULL, NULL, NULL, str));
	if (*str && contains_newline(*str))
	{
		free(buffer);
		return (line_or_null(str, NULL));
	}
	bytes_read = read(fd, buffer, BUFFER_SIZE);
	if (bytes_read == -1)
		return (free_and_null(NULL, NULL, buffer, str));
	line = reading_file(bytes_read, buffer, str, fd);
	free(buffer);
	if (line)
		return (line);
	if (*str && *str[0] == '\0')
		return (free_and_null(NULL, NULL, NULL, str));
	line = *str;
	*str = NULL;
	return (line);
}

char	*get_next_line(int fd)
{
	static char	*str;

	if (!str)
		str = NULL;
	if (fd < 0 || BUFFER_SIZE <= 0 || read(fd, 0, 0) < 0)
		return (free_and_null(NULL, NULL, NULL, &str));
	return (extract_line(&str, fd));
}
// int main()
// {
// 	int	fd;

// 	fd = open("hello.txt", O_RDONLY);
// 	printf("%s" ,get_next_line(fd));
// 	printf("%s" ,get_next_line(fd));
// 	printf("%s" ,get_next_line(fd));
// 	printf("%s" ,get_next_line(fd));
// 	// printf("%s" ,get_next_line(fd));
// 	// printf("%s" ,get_next_line(fd));
// 	// char *str = "hello ndad\0a";
// 	// char *rest = contain_rest(str);
// 	// printf("%s", rest);
// 	// get_next_line(fd);
// 	// get_next_line(fd);
// 	// get_next_line(fd);
// }
