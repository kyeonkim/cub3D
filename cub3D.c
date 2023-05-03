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
	if (sc->map_pointer[(int)check.h * sc->map_width + (int)check.w] == WALL)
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
	screen.pos.h = 5.5; 	// idx % map_width
	screen.pos.w = 3.5;	// idx / map_width
  	screen.dir.h = -1;
	screen.dir.w = 0;
  	screen.plane.h = 0;
	screen.plane.w = 0.66;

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
