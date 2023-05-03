#ifndef CUB3D_H
# define CUB3D_H

# include <stdlib.h>
# include <unistd.h>
# include <stdio.h>
# include <math.h>
# include <errno.h>
# include <fcntl.h>

# include "mlx.h"
# include "lib.h"
# include "get_next_line.h"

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

# define WALL	'1'
# define FLOOR	'0'
# define PLUS	1
# define MINUS	-1

# define SUCCESS 0
# define ERROR 1
# define INVALID_ARGUMENT "Invalid argument"
# define WRONG_MAP "Wrong map file"
# define MALLOC_ERROR "Memory allocation error"
# define MLX_ERROR "Mlx error"

# define C_N 0x0003353 //파랑
# define C_S 0x0005300 //초록
# define C_E 0x0330000 //빨강
# define C_W 0x0535300 //겨자

enum e_element{
	NO = 0,
	SO,
	EA,
	WE,
	F,
	C
};

typedef struct s_list
{
	t_list	*next;
	char	*data;
} t_list;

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
	char			*path;
	// unsigned int	*data;
	int				w;
	int				h;
	//하기 내용 필요한지 확인 필요 (addr 함수 안써도 될 경우 없어도 됨)
	int				bp;
	int				line;
	int				endian;
} t_img;

typedef struct s_screen
{
    int			map_w;
	int			map_h;
	char		*map;
	t_img		bg;
	t_img		no;
	t_img		so;
	t_img		ea;
	t_img		we;
	int			f;
	int			c;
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
void	ft_raycasting(t_screen *sc);
int		red_button(t_screen *sc);
void	ft_draw_screen(t_screen *sc);
void	ft_raycasting(t_screen *sc);

void	ft_error(char *msg);

// need implement
// argument check
//kyeonkim
int		ft_check_map_name(char *name);

int		ft_check_emety_line(char *line);
int		ft_split_len(char **sp_str);

int		ft_identifier(t_screen *sc, char **sp_str, int *check_element, char **element);

void	ft_element(int fd, t_screen *sc);
int		ft_finish_element(int *check_element);
char 	*ft_empty_line_push(int fd);
t_list	*ft_set_map(int fd, t_screen *sc, char *line);

//juhoh
t_list	*ft_lstnew(char *line);
void	ft_lstadd_last(t_list *map_data, t_list *n);

int		ft_check_image(t_screen *sc);
char	*ft_create_map(t_screen *sc, t_list *map_data);

void	ft_put_map_data(char* map, char *data, int start);
void	ft_map_free(t_list *map_data);
int		ft_check_map(t_screen *sc, char *map);

void	ft_set_start_vector(t_screen *sc, int i);



// 내일하자!!!
int		ft_bfs(char *map);

#endif