#include "cub3D.h"

void	my_mlx_pixel_put(t_img *data, int w, int h, int color)
{
	char	*dst;

	dst = data->addr + (h * data->line + w * (data->bp / 8));
	*(unsigned int*)dst = color;
}

void	ft_draw_back_ground(t_img *bg, int h, int color)
{
	int w;

	w = 0;
	while (w < SCREEN_WIDTH)
	{
		my_mlx_pixel_put(bg, w, h, color);
		w++;
	}
}

void	ft_set_back_ground(t_screen *screen, t_img *bg)
{
	int h;

	bg->img = mlx_new_image(screen->mlx, SCREEN_WIDTH, SCREEN_HEIGHT);
	bg->addr = mlx_get_data_addr(bg->img, &bg->bp, &bg->line, &bg->endian);
	h = 0;
	while (h < SCREEN_HEIGHT)
	{
		if (h < SCREEN_HEIGHT / 2)
			ft_draw_back_ground(bg, h, screen->c);
		else
			ft_draw_back_ground(bg, h, screen->f);
		h++;
	}
}

int	red_button(t_screen *sc)
{
	// mlx_destroy_image(p->mlx, p->bg->img);
	mlx_destroy_window(sc->mlx, sc->win);
	exit(EXIT_SUCCESS);
}

void	ft_draw_screen(t_screen *sc)
{
	// ray casting__bg =============================
	ft_set_back_ground(sc, &sc->bg);
	// ray casting__wall =============================
	ft_raycasting(sc);
	mlx_put_image_to_window(sc->mlx, sc->win, sc->bg.img, 0, 0);
}

void	ft_turn_angle(t_screen *sc, double angle)
{
	double	temp_h;
	double	temp_w;
	//방향
	temp_h = sc->dir.h * cos(angle) + sc->dir.w * -sin(angle);
	temp_w = sc->dir.h * sin(angle) + sc->dir.w * cos(angle);
	sc->dir.h = temp_h;
	sc->dir.w = temp_w;
	//plane
	temp_h = sc->plane.h * cos(angle) + sc->plane.w * -sin(angle);
	temp_w = sc->plane.h * sin(angle) + sc->plane.w * cos(angle);
	sc->plane.h = temp_h;
	sc->plane.w = temp_w;
}

void	ft_move(t_screen *sc, int sign, t_vector *obj)
{
	t_vector move;
	t_vector check;

	move = (t_vector){sc->pos.h + sign * obj->h * STEP_SIZE,
						sc->pos.w + sign * obj->w * STEP_SIZE};
	check = (t_vector){sc->pos.h + sign * obj->h * (STEP_SIZE + BUMP_SIZE),
						sc->pos.w + sign * obj->w * (STEP_SIZE + BUMP_SIZE)};
	if (sc->map[(int)check.h * sc->map_w + (int)check.w] == WALL)
		return ;
	sc->pos.h = move.h;
	sc->pos.w = move.w;
}

int	deal_key(int key, t_screen *sc)
{
	if (key == QUIT)
		red_button (sc);
	else if (key == UP || key == DOWN || key == LEFT || key == RIGHT)
	{
		if (key == UP)
			ft_move(sc, PLUS, &sc->dir);
		else if (key == DOWN)
			ft_move(sc, MINUS, &sc->dir);
		else if (key == LEFT)
			ft_move(sc, MINUS, &sc->plane);
		else
			ft_move(sc, PLUS, &sc->plane);
		ft_draw_screen(sc);
	}
	else if (key == TURN_L || key == TURN_R)
	{
		if (key == TURN_L)
			ft_turn_angle(sc, TURN_SIZE);
		else
			ft_turn_angle(sc, -TURN_SIZE);
		ft_draw_screen(sc);
	}
	return (0);
}

void	ft_error(char *msg)
{
	printf("Error\n");
	printf("%s\n", msg);
	exit(ERROR);
}

// basic parsing data
/*

NO ./path_to_the_north_texture

SO ./path_to_the_south_texture

WE ./path_to_the_west_texture

EA ./path_to_the_east_texture

F 220,100,0

C 225,30,0

		1111111111111111111111111
		1000000000110000000000001
		1011000001110000000000001
		1001000000000000000000001
111111111011000001110000000000001
100000000011000001110111111111111
11110111111111011100000010001
11110111111111011101010010001
11000000110101011100000010001
10000000000000001100000010001
10000000000000001101010010001
11000001110101011111011110N0111
11110111 1110101 101111010001
11111111 1111111 111111111111
*/
/*map check
	- space 만 허용
	- 0, 1, NSEW(플레이어 위치와 방향)
	- 플레이어가 없는 경우
	- 벽으로 막혀있지 않은 경우
*/		
/*		dir		plane
		H	W	H	w
	N : -1	0	0	0.66
	S : 1	0	0	-0.66
	E : 0	1	0.66	0
	W : 0	-1	-0.66	0
*/
int	main(int argc, char **argv)
{
	t_screen screen;
	ft_memset(&screen, 0, sizeof(t_screen));
	
	// argument check
	if (argc != 2)
		ft_error(INVALID_ARGUMENT);
	if (ft_check_map_name(argv[1]))	//구현 필요
		ft_error(INVALID_ARGUMENT);
	// fd open check
	int		fd;
	
	fd = open(argv[1], O_RDONLY);
	if (fd == -1)
		ft_error(INVALID_ARGUMENT);

//file check
	//get_next_line 으로 한 줄씩 검사
		//if not map: 아무것도 없거나 white_space만 있는 경우에는 무시
		//6 elements check (순서 상관 없음)
		//형식 검사
			//ft_split으로 나눠서 개수 검사 (2개씩이어야함!)

			//ft_identifier 에서 데이터를 넣어야함
				//identifier 검사 (NO, SO, WE, EA, F, C)
				//id == (F, C) => ft_split(',')해서 3개인지 확인
					//3개 도막 ft_atoi => 0~255 사이 숫자인지 확인
				//중복 elements 확인
	//=====================6 elements check done.
	
	ft_element(fd, &screen);
	/*
	// char	*line;
	// int		check_element[6];

	// //ft_memset 가져와야함
	// ft_memset(check_element, 0, sizeof(int));
	// const char	element[6][3] = {"NO", "SO", "EA", "WE", "F", "C"};

	while (1)
	{
		line = get_next_line(fd);
		if (!line)
			ft_error(WRONG_MAP);
		if (ft_check_emety_line(line))//빈 line인지 체크
			continue;
		char **sp_str = ft_split(line, " ");
		if (ft_split_len(sp_str) != 2)//char** 도막 개수 세기
			ft_error(WRONG_MAP);
		if (ft_identifier(&screen, sp_str, check_element, element))//id 체크 및 옳은 경우 업데이트
			ft_error(WRONG_MAP);
		if (ft_finish_element(check_element))//6 element collect 여부 확인
			break ;
		free(line);
	}
	free(line);
	*/

	//was ft_empty_line_push(fd);
	/*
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
	*/
	
	//if not map: 아무것도 없거나 white_space만 있는 경우에는 무시
	//map 저장용 linked list 생성
	//map => save in linked list (while check W * H size after update)
	ft_set_map(fd, &screen, ft_empty_line_push(fd));
	/*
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
	free(line);
	return (map_data);
	*/

	//file close
	close(fd);

	//NSWE 이미지 열리는지 확인 및 sc.t_img 업데이트
	if (ft_check_image(&screen))//xpm_to_img
		ft_error(WRONG_MAP);

	//(W * H)크기로 "char map[]" 만들기
	//map_linked_list에 있는 내용 map에 저장
	//모두 저장하고 저장된 map_line free해주기

	char	*ft_create_map(sc, map_data);
	/*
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
	*/ //end of ft_create_map()


	//map 검사
		//0, 1, ' ', (NSWE) 으로만 구성됐는지 확인
			// if NSWE  => pos(h, w) 및 dir(0,0) 업데이트
				// pos가 정해져있었다면 중복 위치 => error!
				// NSWE가 하나도 안들어왔다면 => error!
		//벽으로 모두 둘러쌓여 있나요(bfs)

	int	ft_check_map(sc, map);
	/*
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
	*/ // end of ft_check_map(sc, map)


	// temp data =============================
	char map[] = "1111111100000110000011001001100000110000011111111";
	// 1111111
	// 1000001
	// 1000001
	// 1001001
	// 1000001
	// 100N001
	// 1111111
	
	screen.c = 0x0024BED5;
	screen.f = 0x0020BD3A;
	screen.map_w = 7;
	screen.map_h = 7;
	screen.map = map;
	
	//default position
	screen.pos.h = 5.5; 	// idx % map_w
	screen.pos.w = 3.5;	// idx / map_w
  	screen.dir.h = -1;
	screen.dir.w = 0;
  	screen.plane.h = 0;
	screen.plane.w = 0.66;

	// mlx setting =============================
	screen.mlx = mlx_init();
	if (!screen.mlx)
		ft_error(MLX_ERROR);	//이름 바꾸셔도 됩니다...(맘에 안듦)
	screen.win = mlx_new_window(screen.mlx, SCREEN_WIDTH, SCREEN_HEIGHT, "cub3D");
	if (!screen.win)
		ft_error(MLX_ERROR);
		
	ft_draw_screen(&screen);
	// (hook) ray casting__move&&turn =============================
	mlx_key_hook(screen.win, deal_key, &screen);
	mlx_hook(screen.win, ON_DESTROY, 0, red_button, &screen);
	//print screen
	mlx_loop(screen.mlx);
}
