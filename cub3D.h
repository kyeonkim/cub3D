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
# define PLUS 1
# define MINUS -1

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
	double		camera;
	t_vector	rayDir;
	int			mapH;
	int			mapW;
	int			stepH;
    int			stepW;
	t_vector	sideDist;
	t_vector	deltaDist;
	double		perpWallDist;
	int			hit;
    int			side;
	int			drawStart;
	int			drawEnd;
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
    int			map_width;
	int			map_height;
	char		*map_pointer;
	t_img		bg;
	t_img		NO;
	t_img		SO;
	t_img		EA;
	t_img		WE;
	int			F;
	int			C;
    void		*mlx;
	void		*win;
	t_vector	pos;
	t_vector	dir;
	t_vector	plane;
} t_screen;

void	my_mlx_pixel_put(t_img *data, int w, int h, int color);
void	ft_draw_back_ground(t_img *bg, int h, int color);
void	ft_set_back_ground(t_screen *screen, t_img *bg);
void	ft_vetline(t_screen *sc, int w, int start, int end, int color);
void ft_raycasting(t_screen *sc);
int	red_button(t_screen *sc);
void	ft_draw_screen(t_screen *sc);
void ft_raycasting(t_screen *sc);

#endif