/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/05/06 15:30:05 by kyeonkim          #+#    #+#             */
/*   Updated: 2023/05/06 15:40:58 by kyeonkim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3D.h"

void	ft_ray_init(t_screen *sc, t_ray *ray)
{
	if (ray->ray_dir.h < 0)
	{
		ray->step_h = -1;
		ray->side_dist.h = (sc->pos.h - ray->map_h) * ray->delta_dist.h;
	}
	else
	{
		ray->step_h = 1;
		ray->side_dist.h = (ray->map_h + 1.0 - sc->pos.h) * ray->delta_dist.h;
	}
	if (ray->ray_dir.w < 0)
	{
		ray->step_w = -1;
		ray->side_dist.w = (sc->pos.w - ray->map_w) * ray->delta_dist.w;
	}
	else
	{
		ray->step_w = 1;
		ray->side_dist.w = (ray->map_w + 1.0 - sc->pos.w) * ray->delta_dist.w;
	}
}

void	ft_check_hit(t_screen *sc, t_ray *ray)
{
	ray->hit = 0;
	while (ray->hit == 0)
	{
		if (ray->side_dist.h < ray->side_dist.w)
		{
			ray->side_dist.h += ray->delta_dist.h;
			ray->map_h += ray->step_h;
			ray->side = 0;
		}
		else
		{
			ray->side_dist.w += ray->delta_dist.w;
			ray->map_w += ray->step_w;
			ray->side = 1;
		}
		if (sc->map[ray->map_h * sc->map_w + ray->map_w] == '1')
			ray->hit = 1;
	}
}

void	ft_get_height(t_screen *sc, t_ray *ray)
{
	if (ray->side == 0)
		ray->perp_wall_dist = (ray->map_h - sc->pos.h + (1 - ray->step_h) / 2) \
		/ ray->ray_dir.h;
	else
		ray->perp_wall_dist = (ray->map_w - sc->pos.w + (1 - ray->step_w) / 2) \
			/ ray->ray_dir.w;
	ray->line_height = (int)(SCREEN_HEIGHT / ray->perp_wall_dist);
	ray->draw_start = -ray->line_height / 2 + SCREEN_HEIGHT / 2;
	if (ray->draw_start < 0)
		ray->draw_start = 0;
	ray->draw_end = ray->line_height / 2 + SCREEN_HEIGHT / 2;
	if (ray->draw_end >= SCREEN_HEIGHT)
		ray->draw_end = SCREEN_HEIGHT - 1;
}

t_ray	ft_get_raydist(t_screen *sc, int sign, t_vector *dir)
{
	t_ray	x_ray;

	x_ray.ray_dir = (t_vector){dir->h * sign, dir->w * sign};
	x_ray.map_h = (int)sc->pos.h;
	x_ray.map_w = (int)sc->pos.w;
	x_ray.delta_dist = (t_vector)
	{sqrt(1 + pow(x_ray.ray_dir.w, 2) / pow(x_ray.ray_dir.h, 2)), \
	sqrt(1 + pow(x_ray.ray_dir.h, 2) / pow(x_ray.ray_dir.w, 2))};
	ft_ray_init(sc, &x_ray);
	ft_check_hit(sc, &x_ray);
	x_ray.side_dist.h -= x_ray.delta_dist.h;
	x_ray.side_dist.w -= x_ray.delta_dist.w;
	return (x_ray);
}

void	ft_raycasting(t_screen *sc)
{
	int		w;
	t_ray	ray;

	w = 0;
	while (w < SCREEN_WIDTH)
	{
		ray.camera = (2 * w / (double)SCREEN_WIDTH) - 1;
		ray.ray_dir = (t_vector){sc->dir.h + sc->plane.h * ray.camera, \
							sc->dir.w + sc->plane.w * ray.camera};
		ray.map_h = (int)sc->pos.h;
		ray.map_w = (int)sc->pos.w;
		ray.delta_dist = (t_vector){fabs(1 / ray.ray_dir.h), \
									fabs(1 / ray.ray_dir.w)};
		ft_ray_init(sc, &ray);
		ft_check_hit(sc, &ray);
		ft_get_height(sc, &ray);
		ft_draw_wall(sc, &ray, w);
		w++;
	}
}
