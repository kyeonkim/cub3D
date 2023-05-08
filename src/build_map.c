/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   build_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/05/06 15:29:17 by kyeonkim          #+#    #+#             */
/*   Updated: 2023/05/08 12:41:23 by kyeonkim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3D.h"

void	ft_map_free(t_list *map_data)
{
	t_list	*t;

	while (map_data)
	{
		t = map_data;
		map_data = map_data->next;
		free(t->data);
		free(t);
	}
}

void	ft_set_start_vector(t_screen *sc, int i)
{
	if (!(sc->dir.h == 0 && sc->dir.w == 0))
		ft_error(WRONG_MAP);
	sc->pos.h = i / sc->map_w + 0.5;
	sc->pos.w = i % sc->map_w + 0.5;
	if (sc->map[i] == 'N')
	{
		sc->dir.h = -DIR_SIZE;
		sc->plane.w = PLANE_SIZE;
	}
	else if (sc->map[i] == 'S')
	{
		sc->dir.h = DIR_SIZE;
		sc->plane.w = -PLANE_SIZE;
	}
	else if (sc->map[i] == 'W')
	{
		sc->dir.w = -DIR_SIZE;
		sc->plane.h = -PLANE_SIZE;
	}
	else
	{
		sc->dir.w = DIR_SIZE;
		sc->plane.h = PLANE_SIZE;
	}
	sc->map[i] = '0';
}

void	ft_put_map_data(char *map, char *data, int start)
{
	int	i;

	i = -1;
	while (data[++i])
	{
		if (data[i] == '\n')
			break ;
		map[start + i] = data[i];
	}
}

char	*ft_create_map(t_screen *sc, t_list *map_data)
{
	t_list	*p;
	char	*map;
	int		h;

	map = (char *)malloc(sizeof(char) * (sc->map_h * sc->map_w + 1));
	if (!map)
		ft_error(MALLOC_ERROR);
	ft_memset(map, ' ', sc->map_h * sc->map_w);
	h = 0;
	p = map_data;
	while (p)
	{
		ft_put_map_data(map, p->data, h * sc->map_w);
		h++;
		p = p->next;
	}
	map[sc->map_h * sc->map_w] = '\0';
	ft_map_free(map_data);
	return (map);
}

t_list	*ft_set_map(int fd, t_screen *sc, char *line)
{
	t_list	*map_data;
	t_list	*new;
	int		line_len;

	map_data = NULL;
	while (1)
	{
		if (!line)
			break ;
		sc->map_h += 1;
		line_len = ft_strlen(line);
		if (line_len > sc->map_w)
			sc->map_w = line_len;
		new = ft_lstnew(line);
		ft_lstadd_last(&map_data, new);
		free(line);
		line = get_next_line(fd);
	}
	free(line);
	return (map_data);
}
