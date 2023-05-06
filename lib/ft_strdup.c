/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strdup.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/05/06 15:28:42 by kyeonkim          #+#    #+#             */
/*   Updated: 2023/05/06 15:30:11 by kyeonkim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lib.h"

char	*ft_strdup(const char *s1)
{
	char	*s2;
	char	*p;

	s2 = (char *) malloc (sizeof(char) * (ft_strlen(s1) + 1));
	if (!s2)
		return (0);
	p = s2;
	while (*s1)
		*p++ = *s1++;
	*p = 0;
	return (s2);
}
