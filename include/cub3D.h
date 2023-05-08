/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3D.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/05/06 15:27:17 by kyeonkim          #+#    #+#             */
/*   Updated: 2023/05/08 12:41:37 by kyeonkim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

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

# define SCREEN_WIDTH 1280
# define SCREEN_HEIGHT 640
# define STEP_SIZE 0.2
# define BUMP_SIZE 0.2
# define DIR_SIZE 1
# define PLANE_SIZE 1

# define UP 13
# define DOWN 1
# define LEFT 0
# define RIGHT 2
# define QUIT 53
# define TURN_L 123
# define TURN_R 124
# define ON_DESTROY 17

# define FLOOR	'0'
# define WALL	'1'
# define VISIT	'2'
# define PLUS	1
# define MINUS	-1

# define SUCCESS 0
# define ERROR 1
# define INVALID_ARGUMENT "Invalid argument"
# define WRONG_MAP "Wrong map file"
# define MALLOC_ERROR "Memory allocation error"
# define MLX_ERROR "Mlx error"

enum e_element{
	NO = 0,
	SO,
	EA,
	WE,
	F,
	C
};

typedef struct s_deque
{
	int				i;
	struct s_deque	*next;
}	t_deque;

typedef struct s_list
{
	struct s_list	*next;
	char			*data;
}	t_list;

typedef struct s_vector
{
	double	h;
	double	w;
}	t_vector;

typedef struct s_ray
{
	double		camera;
	t_vector	ray_dir;
	int			map_h;
	int			map_w;
	int			step_h;
	int			step_w;
	t_vector	side_dist;
	t_vector	delta_dist;
	double		perp_wall_dist;
	int			hit;
	int			side;
	int			draw_start;
	int			draw_end;
	int			line_height;
}	t_ray;

typedef struct s_img
{
	void			*img;
	char			*addr;
	int				w;
	int				h;
	unsigned int	*data;
	int				bp;
	int				line;
	int				endian;
}	t_img;

typedef struct s_draw
{
	double			wall;
	unsigned int	color;
	int				tex_x;
	int				tex_y;
	double			step;
	double			tex_pos;
}	t_draw;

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
	t_draw		draw;
}	t_screen;

// hook.c
int		ft_red_button(t_screen *sc);
void	ft_turn_angle(t_screen *sc, int sign);
void	ft_move(t_screen *sc, int sign, t_vector *obj);
int		deal_key(int key, t_screen *sc);
// raycasting.c
void	ft_raycasting(t_screen *sc);
t_ray	ft_get_raydist(t_screen *sc, int sign, t_vector *dir);
void	ft_get_height(t_screen *sc, t_ray *ray);
void	ft_check_hit(t_screen *sc, t_ray *ray);
void	ft_ray_init(t_screen *sc, t_ray *ray);
// draw.c
void	ft_draw_wall(t_screen *sc, t_ray *ray, int w);
void	ft_verline(t_screen *sc, t_img *nswe, int w, t_ray *ray);
void	my_mlx_pixel_put(t_img *data, int w, int h, int color);
void	ft_draw_back_ground(t_img *bg, int h, int color);
void	ft_set_back_ground(t_screen *sc, t_img *bg);
// cub3D.c
void	ft_check_file(t_screen *sc, char *file);
void	ft_draw_screen(t_screen *sc);
void	ft_error(char *msg);
// cub3D_utils.c
void	ft_free(char **strs);
int		ft_get_color(char *rgb);
int		ft_check_map_name(char *name);
int		ft_split_len(char **sp_str);
int		ft_check_emety_line(char *line);
// check_element.c
void	ft_set_element(t_screen *sc, int i, char *value);
char	*ft_empty_line_push(int fd);
int		ft_identifier(t_screen *sc, char **sp_str, int *check_element,
			const char element[6][3]);
void	ft_element(int fd, t_screen *sc);
int		ft_finish_element(int *check_element);
//ft_cub_atoi.c
int		ft_cub_atoi(const char *nptr);
// list.c
t_list	*ft_lstnew(char *line);
void	ft_lstadd_last(t_list **map_data, t_list *n);
// check_map.c
int		ft_check_image(t_screen *sc);
void	ft_check_map(t_screen *sc, char *map);
void	ft_isvaild_map(t_screen *sc, char *map);
// build_map.c
t_list	*ft_set_map(int fd, t_screen *sc, char *line);
char	*ft_create_map(t_screen *sc, t_list *map_data);
void	ft_put_map_data(char *map, char *data, int start);
void	ft_set_start_vector(t_screen *sc, int i);
void	ft_map_free(t_list *map_data);
// bfs.c
void	ft_bfs(t_screen *sc, t_deque **deque, char *map);
void	ft_push(t_deque **deque, int i);
int		ft_pop(t_deque **deque);
void	ft_bfs_move(t_deque **deque, char *map, int move);
#endif