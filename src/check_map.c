/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/05/06 15:47:41 by kyeonkim          #+#    #+#             */
/*   Updated: 2023/05/08 17:35:14 by kyeonkim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3D.h"

int	ft_create_image(t_screen *sc, t_img *nsew)
{
	nsew->img = \
		mlx_xpm_file_to_image(sc->mlx, nsew->addr, &(nsew->w), &(nsew->h));
	if (!(nsew->img))
		return (ERROR);
	nsew->data = (unsigned int *)mlx_get_data_addr(nsew->img, &(nsew->bp), \
				&(nsew->line), &(nsew->endian));
	if (!(nsew->data))
		return (ERROR);
	return (SUCCESS);
}

int	ft_check_image(t_screen *sc)
{
	if (ft_create_image(sc, &sc->no))
		return (ERROR);
	if (ft_create_image(sc, &sc->so))
		return (ERROR);
	if (ft_create_image(sc, &sc->ea))
		return (ERROR);
	if (ft_create_image(sc, &sc->we))
		return (ERROR);
	return (SUCCESS);
}

void	ft_check_map(t_screen *sc, char *map)
{
	int	i;

	i = 0;
	while (map[i])
	{
		if (map[i] == 'N' || map[i] == 'S' || map[i] == 'E' || map[i] == 'W')
			ft_set_start_vector(sc, i);
		else if (!(map[i] == WALL || map[i] == FLOOR || map[i] == ' '))
			ft_error(WRONG_MAP);
		i++;
	}
	if (sc->dir.h == 0 && sc->dir.w == 0)
		ft_error(WRONG_MAP);
	ft_isvaild_map(sc, map);
}

void	ft_isvaild_map(t_screen *sc, char *map)
{
	t_deque	*deque;
	int		i;

	i = -1;
	while (++i < sc->map_w)
		if (map[i] == FLOOR || map[(sc->map_h - 1) * sc->map_w + i] == FLOOR)
			ft_error(WRONG_MAP);
	i = -1;
	while (++i < sc->map_h * sc->map_w)
		if (map[i * sc->map_w] == FLOOR \
			|| map[i * sc->map_w + sc->map_w - 1] == FLOOR)
			ft_error(WRONG_MAP);
	i = 0;
	deque = NULL;
	while (map[i])
	{
		if (map[i] == ' ')
		{
			ft_push(&deque, i);
			while (deque)
				ft_bfs(sc, &deque, map);
		}
		i++;
	}
}
