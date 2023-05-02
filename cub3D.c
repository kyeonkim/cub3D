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
			ft_draw_back_ground(bg, h, screen->C);
		else
			ft_draw_back_ground(bg, h, screen->F);
		h++;
	}
}

void	ft_vetline(t_screen *sc, int w, int start, int end, int color)
{
	// printf("start : %d\n", start);
	// printf("end : %d\n", end);
	while (start < end)
	{
		my_mlx_pixel_put(&sc->bg, w, start, color);
		start++;
	}
}

void ft_raycasting(t_screen *sc)
{
	int w = 0;
	double	camera;
	double rayDirH;
	double rayDirW;
	int		mapH;
	int		mapW;
	double sideDistH;
    double sideDistW;
	double deltaDistH;
    double deltaDistW;
	double perpWallDist;
	int stepH;
    int stepW;
	int hit;
    int side;

	while (w < SCREEN_WIDTH)
	{
		camera = (2 * w / (double)SCREEN_WIDTH) - 1; //H-coordinate in camera space
      	rayDirH = sc->dirH + sc->planeH * camera;
      	rayDirW = sc->dirW + sc->planeW * camera;
		mapH = (int)sc->posH;
		mapW = (int)sc->posW;
		//예외처리 필요 (rayDirH == 0) (rayDirW == 0)
		deltaDistH = fabs(1 / rayDirH);
		deltaDistW = fabs(1 / rayDirW);
		// deltaDistH = (rayDirW == 0) ? 0 : ((rayDirH == 0) ? 1 : fabs(1 / rayDirH));
      	// deltaDistW = (rayDirH == 0) ? 0 : ((rayDirW == 0) ? 1 : fabs(1 / rayDirW));
		//ft_ray_init
		if (rayDirH < 0)
		{
			stepH = -1;
			sideDistH = (sc->posH - mapH) * deltaDistH;
		}
		else
		{
			stepH = 1;
			sideDistH = (mapH + 1.0 - sc->posH) * deltaDistH;
		}
		if (rayDirW < 0)
		{
			stepW = -1;
			sideDistW = (sc->posW - mapW) * deltaDistW;
		}
		else
		{
			stepW = 1;
			sideDistW = (mapW + 1.0 - sc->posW) * deltaDistW;
		}
		// ft_check_hit
		hit = 0;
		while (hit == 0)
		{
			if (sideDistH < sideDistW)
			{
				sideDistH += deltaDistH;
				mapH += stepH;
				side = 0;
			}
			else
			{
				sideDistW += deltaDistW;
				mapW += stepW;
				side = 1;
			}
			if (sc->map_pointer[mapH * sc->map_width + mapW] == '1')
				hit = 1;
		}
		// ft_get_height
		if (side == 0)
			perpWallDist = (mapH - sc->posH + (1 - stepH) / 2) / rayDirH;
      	else
			perpWallDist = (mapW - sc->posW + (1 - stepW) / 2) / rayDirW;

		int lineHeight = (int)(SCREEN_HEIGHT / perpWallDist);
		//calculate lowest and highest pixel to fill in current stripe
		int drawStart = -lineHeight / 2 + SCREEN_HEIGHT / 2;
		if (drawStart < 0)
			drawStart = 0;
		int drawEnd = lineHeight / 2 + SCREEN_HEIGHT / 2;
		if (drawEnd >= SCREEN_HEIGHT)
			drawEnd = SCREEN_HEIGHT - 1;
		// ft_draw_wall
		if (side)//east~west
		{
			if (rayDirW > 0)//east
				ft_vetline(sc, w, drawStart, drawEnd, C_E);
			else//west
				ft_vetline(sc, w, drawStart, drawEnd, C_W);
		}
		else//north~south
		{
			if (rayDirH > 0)//south
				ft_vetline(sc, w, drawStart, drawEnd, C_S);
			else//north
				ft_vetline(sc, w, drawStart, drawEnd, C_N);
		}
		w++;
	}
}

int	red_button(t_screen *sc)
{
	// mlx_destroy_image(p->mlx, p->bg->img);
	// mlx_destroy_image(p->mlx, p->wall->img);
	// mlx_destroy_image(p->mlx, p->cha->img);
	// mlx_destroy_image(p->mlx, p->door->img);
	// mlx_destroy_image(p->mlx, p->flower->img);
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
	temp_h = sc->dirH * cos(angle) + sc->dirW * -sin(angle);
	temp_w = sc->dirH * sin(angle) + sc->dirW * cos(angle);
	sc->dirH = temp_h;
	sc->dirW = temp_w;
	//plane
	temp_h = sc->planeH * cos(angle) + sc->planeW * -sin(angle);
	temp_w = sc->planeH * sin(angle) + sc->planeW * cos(angle);
	sc->planeH = temp_h;
	sc->planeW = temp_w;
}

t_vector	ft_create_vector(double h, double w)
{
    t_vector vector;

    vector.h = h;
    vector.w = w;
	return (vector);
}

void	ft_move_forward(t_screen *sc)
{
	t_vector move;
	t_vector check;

	move = ft_create_vector(sc->posH + sc->dirH * STEP_SIZE, \
							sc->posW + sc->dirW * STEP_SIZE);
	check = ft_create_vector(sc->posH + sc->dirH * (STEP_SIZE + BUMP_SIZE), \
							sc->posW + sc->dirW * (STEP_SIZE + BUMP_SIZE));
	if (sc->map_pointer[(int)check.h * sc->map_width + (int)check.w] == WALL)
		return ;
	sc->posH = move.h;
	sc->posW = move.w;
}

void	ft_move_backward(t_screen *sc)
{
	t_vector move;
	t_vector check;

	move = ft_create_vector(sc->posH - sc->dirH * STEP_SIZE, \
							sc->posW - sc->dirW * STEP_SIZE);
	check = ft_create_vector(sc->posH - sc->dirH * (STEP_SIZE + BUMP_SIZE), \
							sc->posW - sc->dirW * (STEP_SIZE + BUMP_SIZE));
	if (sc->map_pointer[(int)check.h * sc->map_width + (int)check.w] == WALL)
		return ;
	sc->posH = move.h;
	sc->posW = move.w;
}

void	ft_move_left(t_screen *sc)
{
	t_vector move;
	t_vector check;

	move = ft_create_vector(sc->posH - sc->planeH * STEP_SIZE, \
							sc->posW - sc->planeW * STEP_SIZE);
	check = ft_create_vector(sc->posH - sc->planeH * (STEP_SIZE + BUMP_SIZE), \
							sc->posW - sc->planeW * (STEP_SIZE + BUMP_SIZE));
	if (sc->map_pointer[(int)check.h * sc->map_width + (int)check.w] == WALL)
		return ;
	sc->posH = move.h;
	sc->posW = move.w;
}

void	ft_move_right(t_screen *sc)
{
	t_vector move;
	t_vector check;

	move = ft_create_vector(sc->posH + sc->planeH * STEP_SIZE, \
							sc->posW + sc->planeW * STEP_SIZE);
	check = ft_create_vector(sc->posH + sc->planeH * (STEP_SIZE + BUMP_SIZE), \
							sc->posW + sc->planeW * (STEP_SIZE + BUMP_SIZE));
	if (sc->map_pointer[(int)check.h * sc->map_width + (int)check.w] == WALL)
		return ;
	sc->posH = move.h;
	sc->posW = move.w;
}

int	deal_key(int key, t_screen *sc)
{
	if (key == QUIT)
		red_button (sc);
	else if (key == UP || key == DOWN || key == LEFT || key == RIGHT)
	{
		if (key == UP)
			ft_move_forward(sc);
		else if (key == DOWN)
			ft_move_backward(sc);
		else if (key == LEFT)
			ft_move_left(sc);
		else
			ft_move_right(sc);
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

int	main(void)
{
	// temp data =============================
	char map[] = "1111111100000110000011001001100000110000011111111";
	// 1111111
	// 1000001
	// 1000001
	// 1001001
	// 1000001
	// 100N001
	// 1111111
	t_screen screen;
	
	screen.C = 0x0024BED5;
	screen.F = 0x0020BD3A;
	screen.map_width = 7;
	screen.map_height = 7;
	screen.map_pointer = map;
	
	//default position
	screen.posH = 5.5; 	// idx % map_width
	screen.posW = 3.5;	// idx / map_width
  	screen.dirH = -1;
	screen.dirW = 0;
  	screen.planeH = 0;
	screen.planeW = 0.66;

	// mlx setting =============================
	screen.mlx = mlx_init();
	if (!screen.mlx)
	{
		//에러 출력 필요
		exit(1);
	}
	screen.win = mlx_new_window(screen.mlx, SCREEN_WIDTH, SCREEN_HEIGHT, "cub3D");
	if (!screen.win)
	{
		//에러 출력 필요
		exit(1);
	}
	ft_draw_screen(&screen);
	// (hook) ray casting__move&&turn =============================
	mlx_key_hook(screen.win, deal_key, &screen);
	mlx_hook(screen.win, ON_DESTROY, 0, red_button, &screen);
	//print screen
	mlx_loop(screen.mlx);
}
/*
if (camera == 0)
{
	printf("%f, %f, %f, %f\n", sc->dirH, sc->dirW, sc->planeH, sc->planeW);
	printf("%f, %d\n", perpWallDist, lineHeight);
	printf("%d, %d\n", drawStart, drawEnd);
}
*/