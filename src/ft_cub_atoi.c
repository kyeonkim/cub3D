/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_cub_atoi.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/05/06 15:29:45 by kyeonkim          #+#    #+#             */
/*   Updated: 2023/05/06 15:43:45 by kyeonkim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lib.h"

int	ft_cub_atoi(const char *nptr)
{
	int	n;
	int	i;

	n = 0;
	i = 0;
	if (nptr[0] == '0' && nptr[1])
		return (-1);
	if (ft_strlen(nptr) > 3)
		return (-1);
	while (nptr[i])
	{
		if (ft_isdigit(nptr[i]))
			n = n * 10 + nptr[i] - '0';
		else
			return (-1);
		i++;
	}
	if (n > 255)
		return (-1);
	return (n);
}
