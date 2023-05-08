/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/05/06 15:29:40 by kyeonkim          #+#    #+#             */
/*   Updated: 2023/05/08 16:54:23 by kyeonkim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3D.h"

void	my_mlx_pixel_put(t_img *data, int w, int h, int color)
{
	char	*dst;

	dst = data->addr + (h * data->line + w * (data->bp / 8));
	*(unsigned int *)dst = color;
}

void	ft_draw_wall(t_screen *sc, t_ray *ray, int w)
{
	if (ray->side)
	{
		if (ray->ray_dir.w > 0)
			ft_verline(sc, &sc->ea, w, ray);
		else
			ft_verline(sc, &sc->we, w, ray);
	}
	else
	{
		if (ray->ray_dir.h > 0)
			ft_verline(sc, &sc->so, w, ray);
		else
			ft_verline(sc, &sc->no, w, ray);
	}
}

void	ft_verline(t_screen *sc, t_img *nswe, int w, t_ray *ray)
{
	t_draw			draw;
	int				y;

	draw = sc->draw;
	if (ray->side == 0)
		draw.wall = sc->pos.w + ray->perp_wall_dist * ray->ray_dir.w;
	else
		draw.wall = sc->pos.h + ray->perp_wall_dist * ray->ray_dir.h;
	draw.wall -= floor(draw.wall);
	draw.tex_x = (int)(draw.wall * (double)nswe->w);
	if (ray->side == 0 && ray->ray_dir.h > 0)
		draw.tex_x = nswe->w - draw.tex_x - 1;
	if (ray->side == 1 && ray->ray_dir.w < 0)
		draw.tex_x = nswe->w - draw.tex_x - 1;
	draw.step = 1.0 * nswe->h / ray->line_height;
	draw.tex_pos = draw.step * \
		(ray->draw_start - SCREEN_HEIGHT / 2 + ray->line_height / 2);
	y = ray->draw_start - 1;
	while (++y < ray->draw_end)
	{
		draw.tex_y = (int)draw.tex_pos;
		draw.tex_pos += draw.step;
		draw.color = nswe->data[nswe->h * draw.tex_y + draw.tex_x];
		my_mlx_pixel_put(&sc->bg, w, y, draw.color);
	}
}

void	ft_draw_back_ground(t_img *bg, int h, int color)
{
	int	w;

	w = 0;
	while (w < SCREEN_WIDTH)
	{
		my_mlx_pixel_put(bg, w, h, color);
		w++;
	}
}

void	ft_set_back_ground(t_screen *sc, t_img *bg)
{
	int	h;

	bg->img = mlx_new_image(sc->mlx, SCREEN_WIDTH, SCREEN_HEIGHT);
	if (!(bg->img))
		ft_error(MLX_ERROR);
	bg->addr = mlx_get_data_addr(bg->img, &bg->bp, &bg->line, &bg->endian);
	if (!(bg->addr))
		ft_error(MLX_ERROR);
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
