#include "cub3D.h"

int		ft_check_image(t_screen *sc)
{
	//n
	sc->no.img = mlx_xpm_file_to_image(sc->mlx, sc->no.addr, &(sc->no.w), &(sc->no.h));
	if (!(sc->no.img))
		return (ERROR);
	//s
	sc->so.img = mlx_xpm_file_to_image(sc->mlx, sc->so.addr, &(sc->so.w), &(sc->so.h));
	if (!(sc->so.img))
		return (ERROR);
	//e
	sc->ea.img = mlx_xpm_file_to_image(sc->mlx, sc->ea.addr, &(sc->ea.w), &(sc->ea.h));
	if (!(sc->ea.img))
		return (ERROR);
	//w
	sc->we.img = mlx_xpm_file_to_image(sc->mlx, sc->we.addr, &(sc->we.w), &(sc->we.h));
	if (!(sc->we.img))
		return (ERROR);
	return (SUCCESS);
}

void	ft_check_map(t_screen *sc, char *map)
{
	int	i;

	i = 0;
	while (map[i])
	{
		//update pos, dir, plane
		if (map[i] == 'N' || map[i] == 'S' || map[i] == 'E' || map[i] == 'W')
			ft_set_start_vector(sc, i);//이 안에서 캐릭터 중복체크도 해야함!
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
