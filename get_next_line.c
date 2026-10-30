/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: davinguy <davinguy@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/30 13:19:01 by davinguy          #+#    #+#             */
/*   Updated: 2026/10/30 17:50:24 by davinguy         ###   ########.fr       */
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
void	*ft_memcpy(void *dest, const void *src, size_t n)
{
	size_t				i;
	unsigned char		*dst_c;
	const unsigned char	*src_c;

	dst_c = dest;
	src_c = src;
	i = 0;
	while (i < n)
	{
		dst_c[i] = src_c[i];
		i++;
	}
	return (dest);
}

char	*ft_strdup(const char *src)
{
	char	*dest;
	size_t	size;

	size = ft_strlen(src) + 1;
	dest = malloc(size);
	if (dest == NULL)
		return (NULL);
	ft_memcpy(dest, src, size);
	return (dest);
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
	int		i;
	char	*cpy;

	cpy = ft_strdup(str);
	i = 0;
	while (cpy[i] != '\0')
	{
		if (cpy[i] == '\n' && cpy[i + 1] != '\0')
		{
			str[i + 1] = '\0';
			return (&cpy[i + 1]);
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

	if (!str)
		str = "";

	bytes_read = read(fd, buffer, BUFFER_SIZE);
	while (bytes_read > 0)
	{
		buffer[bytes_read] = '\0';
		printf("that is buff: %s	", buffer);
		rtn_string = ft_strjoin(str, buffer);
		printf("that is joined: %s	", rtn_string);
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
	
		get_next_line(fd);
		
		
		get_next_line(fd);
		get_next_line(fd);
	// get_next_line(fd);
}