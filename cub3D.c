#include "cub3D.h"

void	my_mlx_pixel_put(t_img *data, int x, int y, int color)
{
	char	*dst;

	dst = data->addr + (y * data->line + x * (data->bp / 8));
	*(unsigned int*)dst = color;
}

void	ft_set_back_ground(t_screen *screen, t_img *bg)
{
	int i;
	int j;

	bg->img = mlx_new_image(screen->mlx, SCREEN_WIDTH, SCREEN_HEIGHT);
	bg->addr = mlx_get_data_addr(bg->img, &bg->bp, &bg->line, &bg->endian);
	i = 0;
	while (i < SCREEN_HEIGHT / 2)
	{
		j = 0;
		while (j < SCREEN_WIDTH)
		{
			my_mlx_pixel_put(bg, j, i, screen->C);
			j++;
		}
		i++;
	}
	while (i < SCREEN_HEIGHT)
	{
		j = 0;
		while (j < SCREEN_WIDTH)
		{
			my_mlx_pixel_put(bg, j, i, screen->F);
			j++;
		}
		i++;
	}
}

int	main(void)
{
	// temp data =============================
	char map[] = "11111111110N00000011000010001100000000110N000000110000000011111111111";
	t_screen screen;
	
	screen.C = 0x0024BED5;
	screen.F = 0x0020BD3A;
	screen.map_width = 10;
	screen.map_height = 7;
	screen.map_pointer = map;
	
	//default position
	screen.posX = 2; 	// idx % map_width
	screen.posY = 4;	// idx / map_width
  	screen.dirX = 0;
	screen.dirY = -1;
  	screen.planeX = 0;
	screen.planeY = 0.66;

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


	mlx_put_image_to_window(screen.mlx, screen.win, screen.bg.img, 0, 0);

	// ray casting__move&&turn =============================
	mlx_loop(screen.mlx);
}