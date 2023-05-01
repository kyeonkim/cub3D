#ifndef CUB3D_H
# define CUB3D_H
# define SCREEN_WIDTH 640
# define SCREEN_HEIGHT 320
# define DIR_SIZE 3
# include "mlx.h"
# include <stdlib.h>
# include <stdio.h>

typedef struct s_img
{
	//추후 수정 필요 (so_long에서 가져옴)
	void			*img;
	char			*addr;
	// unsigned int	*data;
	int				w;
	int				h;
	int				bp;
	int				line;
	int				endian;
} t_img;

typedef struct s_screen
{
    int		map_width;
	int		map_height;
	char	*map_pointer;
	t_img	bg;
	t_img	NO;
	t_img	SO;
	t_img	EA;
	t_img	WE;
	int		F;
	int		C;
    void	*mlx;
	void	*win;
	double	posX;
	double	posY;
	double	dirX;
	double	dirY;
	double	planeX;
	double	planeY;
} t_screen;

#endif