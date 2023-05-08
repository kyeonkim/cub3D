/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3D.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/05/06 15:30:12 by kyeonkim          #+#    #+#             */
/*   Updated: 2023/05/08 12:46:08 by kyeonkim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3D.h"

int	main(int argc, char **argv)
{
	t_screen	sc;

	if (argc != 2)
		ft_error(INVALID_ARGUMENT);
	if (ft_check_map_name(argv[1]))
		ft_error(INVALID_ARGUMENT);
	ft_memset(&sc, 0, sizeof(t_screen));
	ft_check_file(&sc, argv[1]);
	sc.win = mlx_new_window(sc.mlx, SCREEN_WIDTH, SCREEN_HEIGHT, "cub3D");
	if (!sc.win)
		ft_error(MLX_ERROR);
	ft_draw_screen(&sc);
	mlx_hook(sc.win, 2, 0, deal_key, &sc);
	mlx_hook(sc.win, ON_DESTROY, 0, ft_red_button, &sc);
	mlx_loop(sc.mlx);
	return (SUCCESS);
}

void	ft_error(char *msg)
{
	printf("Error\n");
	printf("%s\n", msg);
	exit(ERROR);
}

void	ft_draw_screen(t_screen *sc)
{
	ft_set_back_ground(sc, &sc->bg);
	ft_raycasting(sc);
	mlx_put_image_to_window(sc->mlx, sc->win, sc->bg.img, 0, 0);
}

void	ft_check_file(t_screen *sc, char *file)
{
	int		fd;
	t_list	*map_data;

	fd = open(file, O_RDONLY);
	if (fd == -1)
		ft_error(INVALID_ARGUMENT);
	ft_element(fd, sc);
	map_data = ft_set_map(fd, sc, ft_empty_line_push(fd));
	close(fd);
	sc->mlx = mlx_init();
	if (!sc->mlx)
		ft_error(MLX_ERROR);
	if (ft_check_image(sc))
		ft_error(WRONG_MAP);
	sc->map = ft_create_map(sc, map_data);
	ft_check_map(sc, sc->map);
}
