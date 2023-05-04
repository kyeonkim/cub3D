#include "cub3D.h"



char 	*ft_empty_line_push(int fd)
{
	char	*line;

	while (1)
	{
		line = get_next_line(fd);
		if (!line)
			ft_error(WRONG_MAP);
		if (ft_check_emety_line(line))//빈 line인지 체크
			continue;
		else
			return (line);
	}
}

int		ft_identifier(t_screen *sc, char **sp_str, int *check_element, const char element[6][3])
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
		if (ft_check_emety_line(line))//빈 line인지 체크
			continue;
		sp_str = ft_split(line, ' ');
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

void	ft_set_element(t_screen *sc, int i, char *value)
{
	if (i == NO)
		sc->no.addr = value;
	else if (i == SO)
		sc->so.addr = value;
	else if (i == EA)
		sc->ea.addr = value;
	else if (i == WE)
		sc->we.addr = value;
	else if (i == F)
		sc->f = ft_get_color(value);
	else if (i == C)
		sc->c = ft_get_color(value);
}
