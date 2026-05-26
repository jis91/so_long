/* ************************************************************************** */
/*                                                                            */
/*                                                         ::::::::           */
/*   init.c                                              :+:    :+:           */
/*                                                      +:+                   */
/*   By: jstrasse <marvin@42.fr>                       +#+                    */
/*                                                    +#+                     */
/*   Created: 2026/05/26 17:29:52 by jstrasse       #+#    #+#                */
/*   Updated: 2026/05/26 17:29:54 by jstrasse       ########   odam.nl        */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	load_img(t_game *game, t_img *img, char *path)
{
	img->img_ptr = mlx_xpm_file_to_image(game->mlx, path,
			&img->width, &img->height);
	if (!img->img_ptr)
		error_exit(game, "Error\nFailed to load texture");
}

void	load_textures(t_game *game)
{
	load_img(game, &game->img_wall, "textures/wall.xpm");
	load_img(game, &game->img_floor, "textures/floor.xpm");
	load_img(game, &game->img_collectible, "textures/collectible.xpm");
	load_img(game, &game->img_exit, "textures/exit.xpm");
	load_img(game, &game->img_player, "textures/player.xpm");
}

void	init_mlx(t_game *game)
{
	game->mlx = mlx_init();
	if (!game->mlx)
		error_exit(game, "Error\nMLX init failed");
	game->win = mlx_new_window(game->mlx,
			game->map.width * TILE_SIZE,
			game->map.height * TILE_SIZE,
			"so_long");
	if (!game->win)
		error_exit(game, "Error\nWindow creation failed");
}
