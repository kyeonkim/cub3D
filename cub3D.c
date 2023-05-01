#include "cub3D.h"

void	my_mlx_pixel_put(t_img *data, int w, int h, int color)
{
	char	*dst;

	dst = data->addr + (h * data->line + w * (data->bp / 8));
	*(unsigned int*)dst = color;
}

void	ft_set_back_ground(t_screen *screen, t_img *bg)
{
	int h;
	int w;

	bg->img = mlx_new_image(screen->mlx, SCREEN_WIDTH, SCREEN_HEIGHT);
	bg->addr = mlx_get_data_addr(bg->img, &bg->bp, &bg->line, &bg->endian);
	h = 0;
	while (h < SCREEN_HEIGHT / 2)
	{
		w = 0;
		while (w < SCREEN_WIDTH)
		{
			my_mlx_pixel_put(bg, w, h, screen->C);
			w++;
		}
		h++;
	}
	while (h < SCREEN_HEIGHT)
	{
		w = 0;
		while (w < SCREEN_WIDTH)
		{
			my_mlx_pixel_put(bg, w, h, screen->F);
			w++;
		}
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
		// deltaDistH = fabs(1 / rayDirH);
		// deltaDistW = fabs(1 / rayDirW);

		deltaDistH = (rayDirW == 0) ? 0 : ((rayDirH == 0) ? 1 : fabs(1 / rayDirH));
      	deltaDistW = (rayDirH == 0) ? 0 : ((rayDirW == 0) ? 1 : fabs(1 / rayDirW));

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
		ft_vetline(sc, w, drawStart, drawEnd, 0x0003300);

		// break;
		w++;
	}
}


int	main(void)
{
	// temp data =============================
	char map[] = "111111111110000000011000010001100000000110N000000110000000011111111111";
	// map = {
	// 	1111111111
	// 	1000000001
	// 	1000010001
	// 	1000000001
	// 	10N0000001
	// 	1000000001
	// 	1111111111
	// }
	t_screen screen;
	
	screen.C = 0x0024BED5;
	screen.F = 0x0020BD3A;
	screen.map_width = 10;
	screen.map_height = 7;
	screen.map_pointer = map;
	
	//default position
	screen.posH = 5.5; 	// idx % map_width
	screen.posW = 5.5;	// idx / map_width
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
	
	// ray casting__bg =============================
	ft_set_back_ground(&screen, &screen.bg);
	
	// ray casting__wall =============================
	ft_raycasting(&screen);
	mlx_put_image_to_window(screen.mlx, screen.win, screen.bg.img, 0, 0);
	// ray casting__move&&turn =============================
	mlx_loop(screen.mlx);
}