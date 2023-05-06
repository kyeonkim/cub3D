/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bfs.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/05/06 15:29:12 by kyeonkim          #+#    #+#             */
/*   Updated: 2023/05/06 15:47:29 by kyeonkim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3D.h"

void	ft_bfs(t_screen *sc, t_deque **deque, char *map)
{
	int	cur;

	cur = ft_pop(deque);
	if (map[cur] == VISIT)
		return ;
	map[cur] = VISIT;
	if (cur - sc->map_w >= 0)
		ft_bfs_move(deque, map, cur - sc->map_w);
	if (cur + sc->map_w < sc->map_h * sc->map_w)
		ft_bfs_move(deque, map, cur + sc->map_w);
	if (cur % sc->map_w != 0)
		ft_bfs_move(deque, map, cur - 1);
	if ((cur + 1) % sc->map_w != 0)
		ft_bfs_move(deque, map, cur + 1);
}

void	ft_push(t_deque **deque, int i)
{
	t_deque	*p;
	t_deque	*new;

	new = (t_deque *)malloc(sizeof(t_deque));
	if (!new)
		ft_error(MALLOC_ERROR);
	new->i = i;
	new->next = NULL;
	if (!(*deque))
		*deque = new;
	else
	{
		p = *deque;
		while (p->next)
			p = p->next;
		p->next = new;
	}
}

int	ft_pop(t_deque **deque)
{
	int		cur;
	t_deque	*temp;

	temp = *deque;
	cur = temp->i;
	(*deque) = (*deque)->next;
	free(temp);
	return (cur);
}

void	ft_bfs_move(t_deque **deque, char *map, int move)
{
	if (map[move] == ' ')
		ft_push(deque, move);
	else if (map[move] == FLOOR)
		ft_error(WRONG_MAP);
}
