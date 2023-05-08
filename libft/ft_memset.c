/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memset.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/05/06 15:28:11 by kyeonkim          #+#    #+#             */
/*   Updated: 2023/05/06 15:30:06 by kyeonkim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lib.h"

void	*ft_memset(void *b, int c, size_t len)
{
	unsigned char	uc;
	void			*p;

	uc = c;
	p = b;
	while (len--)
		*(unsigned char *)p++ = uc;
	return (b);
}
