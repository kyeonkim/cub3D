/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/05/06 15:28:24 by kyeonkim          #+#    #+#             */
/*   Updated: 2023/05/06 15:30:43 by kyeonkim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lib.h"

static char	**ft_new_strs(char **strs, const char *s, char c, int word_count);
static char	*ft_strndup(const char *s, size_t n);
static int	ft_word_count(const char *s, char c);
static void	ft_all_free(char **strs, int word_count);

char	**ft_split(char const *s, char c)
{
	char	**strs;
	int		word_count;

	if (*s == c || s[ft_strlen(s) - 1] == c)
		return (NULL);
	word_count = ft_word_count(s, c);
	strs = (char **) malloc ((word_count + 1) * sizeof(char *));
	if (!strs)
		return (NULL);
	strs = ft_new_strs(strs, s, c, word_count);
	return (strs);
}

static char	**ft_new_strs(char **strs, const char *s, char c, int word_count)
{
	const char	*start;
	char		*str;
	int			count;

	count = 0;
	while (count < word_count)
	{
		while (*s && *s == c)
			s++;
		start = s;
		while (*s && !(*s == c || *s == '\n'))
			s++;
		str = ft_strndup(start, s - start);
		if (!str)
		{
			ft_all_free(strs, count);
			free(strs);
			return (0);
		}
		strs[count] = str;
		count++;
	}
	strs[count] = 0;
	return (strs);
}

static void	ft_all_free(char **strs, int count)
{
	while (count--)
		free(strs[count]);
}

static char	*ft_strndup(const char *s, size_t n)
{
	char	*str;
	char	*p;

	str = (char *) malloc (n * sizeof(char) + 1);
	if (!str)
		return (0);
	p = str;
	while (*s && n--)
		*p++ = *s++;
	*p = 0;
	return (str);
}

static int	ft_word_count(const char *s, char c)
{
	int		word_count;
	int		sign;

	word_count = 0;
	while (*s)
	{
		sign = 0;
		while (*s && (*s == c || *s == '\n'))
			s++;
		while (*s && !(*s == c || *s == '\n'))
		{
			sign = 1;
			s++;
		}
		if (sign)
			word_count++;
	}
	return (word_count);
}
