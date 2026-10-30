/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: davinguy <davinguy@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/30 13:19:01 by davinguy          #+#    #+#             */
/*   Updated: 2026/10/30 17:11:45 by davinguy         ###   ########.fr       */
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

char	*contain_nl(char *str)
{
	int	i;

	i = 0;
	while (str[i] != '\0')
	{
		if (str[i] == '\n' && str[i + 1] != '\0')
		{
			str[i + 1] = '\0';
			return ((char *)&str[i + 1]);
		}
		i++;
	}
	return (NULL);
}


char	*get_next_line(int fd)
{
	char		buffer[BUFFER_SIZE + 1];
	ssize_t		bytes_read;
	static char	*str;
	char		*rtn_string;

	rtn_string = NULL;
	if (rtn_string == NULL)
		rtn_string = "";

	bytes_read = read(fd, buffer, BUFFER_SIZE);
	while (bytes_read > 0)
	{
		buffer[bytes_read] = '\0';
		rtn_string = ft_strjoin(rtn_string, buffer);
		str = contain_nl(rtn_string);
		if (str)
			return (rtn_string);
		bytes_read = read(fd, buffer, BUFFER_SIZE);
	}
	close(fd);
	return ("");
}
int main()
{
	int	fd;

	fd = open("hello.txt", O_RDONLY);
	printf("%s", get_next_line(fd));
		printf("%s", get_next_line(fd));
			printf("%s", get_next_line(fd));
	// get_next_line(fd);
}