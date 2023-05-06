/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3D_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/05/06 15:29:34 by kyeonkim          #+#    #+#             */
/*   Updated: 2023/05/06 16:19:55 by kyeonkim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3D.h"

int	ft_check_map_name(char *name)
{
	int	i;

	i = ft_strlen(name) - 4;
	if (i < 1 || ft_memcmp(&name[i], ".cub", 4))
		return (ERROR);
	return (SUCCESS);
}

int	ft_split_len(char **sp_str)
{
	int		len;

	if (!sp_str)
		return (0);
	len = 0;
	while (sp_str[len])
		len++;
	return (len);
}

int	ft_check_emety_line(char *line)
{
	int		i;

	i = 0;
	while (line[i])
	{
		if (!(line[i] == '\n' || line[i] == ' '))
			return (0);
		i++;
	}
	free(line);
	return (1);
}

int	ft_get_color(char *rgb)
{
	char	**color_value;
	int		value;
	int		color;
	int		i;

	color_value = ft_split(rgb, ',');
	if (ft_split_len(color_value) != 3)
		ft_error(WRONG_MAP);
	i = 0;
	color = 0;
	while (color_value[i])
	{
		value = ft_cub_atoi(color_value[i]);
		if (value == -1)
			ft_error(WRONG_MAP);
		color |= value << ((2 - i) * 8);
		i++;
	}
	ft_free(color_value);
	return (color);
}

void	ft_free(char **strs)
{
	int		i;

	i = 0;
	while (strs[i])
	{
		free(strs[i]);
		i++;
	}
	free(strs);
}
