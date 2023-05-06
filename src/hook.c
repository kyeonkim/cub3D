/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hook.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/05/06 15:29:53 by kyeonkim          #+#    #+#             */
/*   Updated: 2023/05/06 15:39:51 by kyeonkim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3D.h"

int	ft_red_button(t_screen *sc)
{
	mlx_destroy_image(sc->mlx, sc->bg.img);
	mlx_destroy_image(sc->mlx, sc->no.img);
	mlx_destroy_image(sc->mlx, sc->so.img);
	mlx_destroy_image(sc->mlx, sc->ea.img);
	mlx_destroy_image(sc->mlx, sc->we.img);
	mlx_destroy_window(sc->mlx, sc->win);
	exit(EXIT_SUCCESS);
}

void	ft_turn_angle(t_screen *sc, int sign)
{
	const double	angle = sign * (M_PI / 60);
	double			temp_h;
	double			temp_w;

	temp_h = sc->dir.h * cos(angle) + sc->dir.w * -sin(angle);
	temp_w = sc->dir.h * sin(angle) + sc->dir.w * cos(angle);
	sc->dir.h = temp_h;
	sc->dir.w = temp_w;
	temp_h = sc->plane.h * cos(angle) + sc->plane.w * -sin(angle);
	temp_w = sc->plane.h * sin(angle) + sc->plane.w * cos(angle);
	sc->plane.h = temp_h;
	sc->plane.w = temp_w;
}

void	ft_move(t_screen *sc, int sign, t_vector *obj)
{
	t_vector	move;
	t_ray		ray;
	double		dis_check;

	move = (t_vector){sc->pos.h + sign * obj->h * STEP_SIZE, \
						sc->pos.w + sign * obj->w * STEP_SIZE};
	ray = ft_get_raydist(sc, sign, obj);
	dis_check = STEP_SIZE + BUMP_SIZE;
	if ((ray.side && ray.side_dist.w > dis_check) || \
		(!ray.side && ray.side_dist.h > dis_check))
	{
		sc->pos.h = move.h;
		sc->pos.w = move.w;
	}
}

int	deal_key(int key, t_screen *sc)
{
	if (key == QUIT)
		ft_red_button (sc);
	else if (key == UP || key == DOWN || key == LEFT || key == RIGHT)
	{
		if (key == UP)
			ft_move(sc, PLUS, &sc->dir);
		else if (key == DOWN)
			ft_move(sc, MINUS, &sc->dir);
		else if (key == LEFT)
			ft_move(sc, MINUS, &sc->plane);
		else
			ft_move(sc, PLUS, &sc->plane);
		ft_draw_screen(sc);
	}
	else if (key == TURN_L || key == TURN_R)
	{
		if (key == TURN_L)
			ft_turn_angle(sc, PLUS);
		else
			ft_turn_angle(sc, MINUS);
		ft_draw_screen(sc);
	}
	return (0);
}
