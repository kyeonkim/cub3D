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

void	ft_set_back_ground(t_screen *sc, t_img *bg)
{
	int h;

	bg->img = mlx_new_image(sc->mlx, SCREEN_WIDTH, SCREEN_HEIGHT);
	bg->addr = mlx_get_data_addr(bg->img, &bg->bp, &bg->line, &bg->endian);
	h = 0;
	while (h < SCREEN_HEIGHT)
	{
		if (h < SCREEN_HEIGHT / 2)
			ft_draw_back_ground(bg, h, sc->c);
		else
			ft_draw_back_ground(bg, h, sc->f);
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


void	ft_check_file(t_screen *sc, char *file)
{
	int		fd;
	t_list	*map_data;

	fd = open(file, O_RDONLY);
	if (fd == -1)
		ft_error(INVALID_ARGUMENT);
	ft_memset(sc, 0, sizeof(t_screen));
	ft_element(fd, sc);
	map_data = ft_set_map(fd, sc, ft_empty_line_push(fd));
	close(fd);
	sc->mlx = mlx_init();
	if (!sc->mlx)
		ft_error(MLX_ERROR);
	if (ft_check_image(sc))
		ft_error(WRONG_MAP);
	sc->map = ft_create_map(sc, map_data);
	ft_check_map(sc, sc->map);
}

int	main(int argc, char **argv)
{
	t_screen sc;

	if (argc != 2)
		ft_error(INVALID_ARGUMENT);
	if (ft_check_map_name(argv[1]))
		ft_error(INVALID_ARGUMENT);
	ft_check_file(&sc, argv[1]);
	// mlx setting =============================
	sc.win = mlx_new_window(sc.mlx, SCREEN_WIDTH, SCREEN_HEIGHT, "cub3D");
	if (!sc.win)
		ft_error(MLX_ERROR);
	ft_draw_screen(&sc);
	// (hook) ray casting__move&&turn =============================
	mlx_key_hook(sc.win, deal_key, &sc);
	mlx_hook(sc.win, ON_DESTROY, 0, red_button, &sc);
	//print sc
	mlx_loop(sc.mlx);
}
