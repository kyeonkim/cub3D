#include "cub3D.h"

void	ft_verline(t_screen *sc, int w, int start, int end, int color)
{
	while (start < end)
	{
		my_mlx_pixel_put(&sc->bg, w, start, color);
		start++;
	}
}

void	ft_ray_init(t_screen *sc, t_ray *ray)
{
	if (ray->rayDir.h < 0)
	{
		ray->stepH = -1;
		ray->sideDist.h = (sc->pos.h - ray->mapH) * ray->deltaDist.h;
	}
	else
	{
		ray->stepH = 1;
		ray->sideDist.h = (ray->mapH + 1.0 - sc->pos.h) * ray->deltaDist.h;
	}
	if (ray->rayDir.w < 0)
	{
		ray->stepW = -1;
		ray->sideDist.w = (sc->pos.w - ray->mapW) * ray->deltaDist.w;
	}
	else
	{
		ray->stepW = 1;
		ray->sideDist.w = (ray->mapW + 1.0 - sc->pos.w) * ray->deltaDist.w;
	}
}

void	ft_check_hit(t_screen *sc, t_ray *ray)
{
	ray->hit = 0;
	while (ray->hit == 0)
	{
		if (ray->sideDist.h < ray->sideDist.w)
		{
			ray->sideDist.h += ray->deltaDist.h;
			ray->mapH += ray->stepH;
			ray->side = 0;
		}
		else
		{
			ray->sideDist.w += ray->deltaDist.w;
			ray->mapW += ray->stepW;
			ray->side = 1;
		}
		if (sc->map[ray->mapH * sc->map_w + ray->mapW] == '1')
			ray->hit = 1;
	}
}

void	ft_get_height(t_screen *sc, t_ray *ray)
{
	int	lineHeight;

	if (ray->side == 0)
		ray->perpWallDist = (ray->mapH - sc->pos.h + (1 - ray->stepH) / 2) / ray->rayDir.h;
	else
		ray->perpWallDist = (ray->mapW - sc->pos.w + (1 - ray->stepW) / 2) / ray->rayDir.w;
	lineHeight = (int)(SCREEN_HEIGHT / ray->perpWallDist);
	//calculate lowest and highest pixel to fill in current stripe
	ray->drawStart = -lineHeight / 2 + SCREEN_HEIGHT / 2;
	if (ray->drawStart < 0)
		ray->drawStart = 0;
	ray->drawEnd = lineHeight / 2 + SCREEN_HEIGHT / 2;
	if (ray->drawEnd >= SCREEN_HEIGHT)
		ray->drawEnd = SCREEN_HEIGHT - 1;
}

void	ft_draw_wall(t_screen *sc, t_ray *ray, int w)
{
	if (ray->side)
	{
		if (ray->rayDir.w > 0)
			ft_verline(sc, w, ray->drawStart, ray->drawEnd, C_E);
		else
			ft_verline(sc, w, ray->drawStart, ray->drawEnd, C_W);
	}
	else
	{
		if (ray->rayDir.h > 0)
			ft_verline(sc, w, ray->drawStart, ray->drawEnd, C_S);
		else
			ft_verline(sc, w, ray->drawStart, ray->drawEnd, C_N);
	}
}

t_ray	ft_get_raydist(t_screen *sc, int sign, t_vector *dir)
{
	t_ray	x_ray;

	x_ray.rayDir = (t_vector){dir->h * sign, dir->w * sign};
	x_ray.mapH = (int)sc->pos.h;
	x_ray.mapW = (int)sc->pos.w;
	x_ray.deltaDist = (t_vector)
	{sqrt(1 + pow(x_ray.rayDir.w, 2) / pow(x_ray.rayDir.h, 2)),
	sqrt(1 + pow(x_ray.rayDir.h, 2) / pow(x_ray.rayDir.w, 2))};
	ft_ray_init(sc, &x_ray);
	ft_check_hit(sc, &x_ray);
	x_ray.sideDist.h -= x_ray.deltaDist.h;
	x_ray.sideDist.w -= x_ray.deltaDist.w;
	printf("deltaDist : %f %f\n",x_ray.deltaDist.h, x_ray.deltaDist.w);
	printf("sideDist : %f %f\n",x_ray.sideDist.h, x_ray.sideDist.w);
	return (x_ray);
}

void ft_raycasting(t_screen *sc)
{
	int w = 0;
	t_ray	ray;

	while (w < SCREEN_WIDTH)
	{
		//H-coordinate in camera space
		ray.camera = (2 * w / (double)SCREEN_WIDTH) - 1; 
		ray.rayDir = (t_vector){sc->dir.h + sc->plane.h * ray.camera, 
							sc->dir.w + sc->plane.w * ray.camera};
		ray.mapH = (int)sc->pos.h;
		ray.mapW = (int)sc->pos.w;
		ray.deltaDist = (t_vector){fabs(1 / ray.rayDir.h), 
									fabs(1 / ray.rayDir.w)};
		ft_ray_init(sc, &ray);
		ft_check_hit(sc, &ray);
		ft_get_height(sc, &ray);
		ft_draw_wall(sc, &ray, w);
		w++;
	}
}