/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_element.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/05/06 15:29:25 by kyeonkim          #+#    #+#             */
/*   Updated: 2023/05/06 16:16:05 by kyeonkim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3D.h"

char	*ft_empty_line_push(int fd)
{
	char	*line;

	while (1)
	{
		line = get_next_line(fd);
		if (!line)
			ft_error(WRONG_MAP);
		if (ft_check_emety_line(line))
			continue ;
		else
			return (line);
	}
}

int	ft_identifier(t_screen *sc, char **sp_str, int *check_element, \
	const char element[6][3])
{
	int	i;

	i = 0;
	while (i < 6)
	{
		if (!ft_strncmp(sp_str[0], element[i], 3))
		{
			if (check_element[i])
				return (ERROR);
			check_element[i] = 1;
			break ;
		}
		i++;
	}
	if (i == 6)
		return (ERROR);
	ft_set_element(sc, i, sp_str[1]);
	return (SUCCESS);
}

void	ft_element(int fd, t_screen *sc)
{
	char		*line;
	char		**sp_str;
	int			check_element[6];
	const char	element[6][3] = {"NO", "SO", "EA", "WE", "F", "C"};

	ft_memset(check_element, 0, sizeof(int) * 6);
	while (1)
	{
		line = get_next_line(fd);
		if (!line)
			ft_error(WRONG_MAP);
		if (ft_check_emety_line(line))
			continue ;
		sp_str = ft_split(line, ' ');
		if (ft_split_len(sp_str) != 2)
			ft_error(WRONG_MAP);
		if (ft_identifier(sc, sp_str, check_element, element))
			ft_error(WRONG_MAP);
		if (ft_finish_element(check_element))
			break ;
		ft_free(sp_str);
		free(line);
	}
	ft_free(sp_str);
	free(line);
}

int	ft_finish_element(int *check_element)
{
	if (check_element[0] == 1 && check_element[1] == 1
		&& check_element[2] == 1 && check_element[3] == 1
		&& check_element[4] == 1 && check_element[5] == 1)
		return (1);
	return (0);
}

void	ft_set_element(t_screen *sc, int i, char *value)
{
	if (i == NO)
		sc->no.addr = ft_strdup(value);
	else if (i == SO)
		sc->so.addr = ft_strdup(value);
	else if (i == EA)
		sc->ea.addr = ft_strdup(value);
	else if (i == WE)
		sc->we.addr = ft_strdup(value);
	else if (i == F)
		sc->f = ft_get_color(value);
	else if (i == C)
		sc->c = ft_get_color(value);
}
