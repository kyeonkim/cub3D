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
		free(line);
	}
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
		if (!new)
			ft_error(MALLOC_ERROR);
		ft_lstadd_last(map_data, new);
		// free(line); free하면 안됨..! (리스트 안에서 사용함)
		line = get_next_line(fd);
	}
	free(line);//eof일 경우
	return (map_data);
}

t_list	*ft_lstnew(char *line)
{
	t_list	*result;

	result = (t_list *)malloc(sizeof(t_list));
	if (!result)
		ft_error(MALLOC_ERROR);
	result->data = line;
	result->next = 0;
	return (result);
}

void	ft_lstadd_last(t_list *map_data, t_list *new_list)
{
	t_list	*temp;

	// if (!new_list)
	// 	ft_error(MALLOC_ERROR);
	if (!map_data)
		*map_data = *new_list;
	else
	{
		temp = map_data;
		while (temp->next != 0)
			temp = temp->next;
		temp->next = new_list;
	}
}

//NSWE 이미지 열리는지 확인 및 sc.t_img 업데이트
int		ft_check_image(t_screen *sc)
{
	//n
	sc->no.img = mlx_xpm_file_to_image(sc->mlx, sc->no.addr, &(sc->no.w), &(sc->no.h));
	if (!(sc->no.img))
		ft_error(WRONG_MAP);
	//s
	sc->so.img = mlx_xpm_file_to_image(sc->mlx, sc->so.addr, &(sc->so.w), &(sc->so.h));
	if (!(sc->so.img))
		ft_error(WRONG_MAP);
	//e
	sc->ea.img = mlx_xpm_file_to_image(sc->mlx, sc->ea.addr, &(sc->ea.w), &(sc->ea.h));
	if (!(sc->ea.img))
		ft_error(WRONG_MAP);
	//w
	sc->we.img = mlx_xpm_file_to_image(sc->mlx, sc->we.addr, &(sc->we.w), &(sc->we.h));
	if (!(sc->we.img))
		ft_error(WRONG_MAP);
}

void	ft_put_map_data(char* map, char *data, int start)
{
	int	i;

	i = -1;
	while(data[++i])
	{
		map[start + i] = data[i];
	}
}

void	ft_map_free(t_list *map_data)
{
	t_list	*t;

	while(map_data)
	{
		t = map_data;
		map_data = map_data->next;
		free(t->data);
		free(t);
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
	ft_memset(map, ' ', sizeof(char *));
	h = 0;
	p = map_data;
	while (p)
	{
		ft_put_map_data(map, p->data, h * sc->map_w);
		h++;
		p = p->next;
	}
	map[sc->map_h * sc->map_w] = '\0';
	ft_map_free(map_data); //lst, data 둘 다 free 필요
	return (map);
}

int		ft_check_map(t_screen *sc, char *map)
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
	if (ft_bfs(map))
		ft_error(WRONG_MAP);
}

/*		dir		plane
		H	W	H	w
	N : -1	0	0	0.66
	S : 1	0	0	-0.66
	E : 0	1	0.66	0
	W : 0	-1	-0.66	0
*/
void	ft_set_start_vector(t_screen *sc, int i)
{
	if (!(sc->dir.h == 0 && sc->dir.w == 0))
		ft_error(WRONG_MAP);
	if (sc->map[i] == 'N')
	{
		sc->dir.h = -1;
		sc->plane.w = 0.66;
	}
	else if (sc->map[i] == 'S')
	{
		sc->dir.h = 1;
		sc->plane.w = -0.66;
	}
	else if (sc->map[i] == 'W')
	{
		sc->dir.w = -1;
		sc->plane.h = -0.66;
	}
	else//East
	{
		sc->dir.w = 1;
		sc->plane.h = 0.66;
	}
}