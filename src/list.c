/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   list.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/05/06 15:29:59 by kyeonkim          #+#    #+#             */
/*   Updated: 2023/05/06 15:29:59 by kyeonkim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3D.h"

t_list	*ft_lstnew(char *line)
{
	t_list	*result;

	result = (t_list *)malloc(sizeof(t_list));
	if (!result)
		ft_error(MALLOC_ERROR);
	result->data = ft_strdup(line);
	result->next = 0;
	return (result);
}

void	ft_lstadd_last(t_list **map_data, t_list *new_list)
{
	t_list	*temp;

	if (!(*map_data))
		*map_data = new_list;
	else
	{
		temp = *map_data;
		while (temp->next != 0)
			temp = temp->next;
		temp->next = new_list;
	}
}
