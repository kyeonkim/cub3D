/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/08/18 14:56:30 by kyeonkim          #+#    #+#             */
/*   Updated: 2023/05/06 15:29:04 by kyeonkim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static void	*gnl_calloc(size_t count, size_t size)
{
	void	*arr;
	size_t	len;
	void	*p;

	arr = (void *) malloc (size * count);
	if (!arr)
		return (0);
	len = 0;
	p = arr;
	while (len < count * size)
	{
		*(unsigned char *)p++ = (unsigned char)0;
		len++;
	}
	return (arr);
}

static char	*ft_gnl_check(char *str, t_info *info)
{
	char	*substr;
	char	*find;

	if (!str || *str == 0)
	{
		free(str);
		return (0);
	}
	find = gnl_strchr(str, '\n');
	if (find)
	{
		substr = gnl_substr(str, 0, find - str + 1);
		if (*(find + 1) != 0)
			info -> str = gnl_strdup(find + 1);
		free(str);
		return (substr);
	}
	return (str);
}

char	*get_next_line(int fd)
{
	static t_info	info;
	char			*str;

	if (fd < 0 || BUFFER_SIZE < 0 || read(fd, info.str, 0) == -1)
		return (0);
	str = NULL;
	if (info.str)
	{
		str = gnl_strdup(info.str);
		free(info.str);
	}
	while (1)
	{
		info.str = gnl_calloc(BUFFER_SIZE + 1, sizeof(char));
		info.size = read(fd, info.str, BUFFER_SIZE);
		str = gnl_strjoin(str, info.str);
		free(info.str);
		info.str = NULL;
		if (gnl_strchr(str, '\n'))
			return (ft_gnl_check(str, &info));
		if (info.size == 0)
			break ;
	}
	return (ft_gnl_check(str, &info));
}
