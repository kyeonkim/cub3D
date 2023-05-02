#ifndef CUB3D_H
# define CUB3D_H

# include "mlx.h"
# include <stdlib.h>
# include <stdio.h>
# include <math.h>

# define SCREEN_WIDTH 640
# define SCREEN_HEIGHT 320
# define STEP_SIZE 0.1
# define TURN_SIZE (M_PI / 4)
# define BUMP_SIZE 0.1

# define UP 13
# define DOWN 1
# define LEFT 0
# define RIGHT 2
# define QUIT 53
# define TURN_L 123
# define TURN_R 124
# define ON_DESTROY 17

# define WALL '1'
# define H		0
# define W		1

# define C_N 0x0003353 //파랑
# define C_S 0x0005300 //초록
# define C_E 0x0330000 //빨강
# define C_W 0x0535300 //겨자

typedef struct s_vector
{
	double	h;
	double	w;
} t_vector;

typedef struct s_ray
{
	double	camera;
	double	rayDirH;
	double	rayDirW;
	int		mapH;
	int		mapW;
	double	sideDistH;
    double	sideDistW;
	double	deltaDistH;
    double	deltaDistW;
	double	perpWallDist;
	int		stepH;
    int		stepW;
	int		hit;
    int		side;
} t_ray;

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
	double	posH;
	double	posW;
	double	dirH;
	double	dirW;
	double	planeH;
	double	planeW;
} t_screen;

#endif