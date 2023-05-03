#include "cub3D.h"

int		ft_check_map_name(char *name)
{
	int	i;

	i = ft_strlen(name) - 4;
	if (i < 1 || ft_memcmp(&name[i], ".cub", 4))
		ft_error(INVALID_ARGUMENT);
	return (SUCCESS);
}

int		ft_check_emety_line(char *line)
{
	int		i;

	i = 0;
	while (line[i])
	{
		if (!(line[i] == '\n' || line[i] == ' '))
			return (0);
		i++;
	}
	return (1);
}

int		ft_split_len(char **sp_str)
{
	int		len;

	len = 0;
	while (sp_str[len])
		len++;
	return (len);
}

int		ft_identifier(t_screen *sc, char **sp_str, int *check_element, char **element)
{
	int	i;

	i = 0;
	while (i < 6)
	{
		//n compare check
		if (!ft_strncmp(sp_str[0], element[i], 3))
		{
			if (check_element[i])
				ft_error(INVALID_ARGUMENT);
			check_element[i] = 1;
			break ;
		}
		i++;
	}
	if (i == 6)
		ft_error(INVALID_ARGUMENT);
	else if (i == NO)
		sc->no.path = sp_str[1];
	else if (i == SO)
		sc->so.path = sp_str[1];
	else if (i == EA)
		sc->ea.path = sp_str[1];
	else if (i == WE)
		sc->we.path = sp_str[1];
	else if (i == F || i == C)
	{
		char	**color_value;
		int		value;
		int		color;

		color_value = ft_split(sp_str[1], ',');
		if (ft_split_len(color_value) != 3)
			ft_error(INVALID_ARGUMENT);
		i = 0;
		color = 0;
		while (color_value[i])
		{
			value = ft_cub_atoi(color_value[i]);
			if (value == -1)
				ft_error(INVALID_ARGUMENT);
			color |= value<<((2 - i) * 8);
			i++;
		}
	}

}

void	ft_element(int fd, t_screen *sc)
{
	char		 *line;
	char		 **sp_str;
	int			check_element[6];
	const char	element[6][3] = {"NO", "SO", "EA", "WE", "F", "C"};

	ft_memset(check_element, 0, sizeof(int));
	while (1)
	{
		line = get_next_line(fd);
		if (!line)
			ft_error(WRONG_MAP);
		if (ft_check_emety_line(line))//빈 line인지 체크
			continue;
		sp_str = ft_split(line, " ");
		if (ft_split_len(sp_str) != 2)//char** 도막 개수 세기
			ft_error(WRONG_MAP);
		if (ft_identifier(sc, sp_str, check_element, element))//id 체크 및 옳은 경우 업데이트
			ft_error(WRONG_MAP);
		if (ft_finish_element(check_element))//6 element collect 여부 확인
			break ;
		free(line);
	}
	free(line);
}

int		ft_finish_element(int *check_element)
{
	if (check_element[0] == 1 && check_element[1] == 1
		&& check_element[2] == 1 && check_element[3] == 1
		&& check_element[4] == 1 && check_element[5] == 1)
		return (1);
	return (0);
}
