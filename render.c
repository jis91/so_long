/* ************************************************************************** */
/*                                                                            */
/*                                                         ::::::::           */
/*   render.c                                            :+:    :+:           */
/*                                                      +:+                   */
/*   By: jstrasse <marvin@42.fr>                       +#+                    */
/*                                                    +#+                     */
/*   Created: 2026/05/26 17:18:37 by jstrasse       #+#    #+#                */
/*   Updated: 2026/05/26 17:18:49 by jstrasse       ########   odam.nl        */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	render_tile(t_game *game, int x, int y)
{
	mlx_put_image_to_window(game->mlx, game->win,
		game->img_floor.img_ptr, x * TILE_SIZE, y * TILE_SIZE);
	if (game->map.grid[y][x] == '1')
		mlx_put_image_to_window(game->mlx, game->win,
			game->img_wall.img_ptr, x * TILE_SIZE, y * TILE_SIZE);
	else if (game->map.grid[y][x] == 'C')
		mlx_put_image_to_window(game->mlx, game->win,
			game->img_collectible.img_ptr, x * TILE_SIZE, y * TILE_SIZE);
	else if (game->map.grid[y][x] == 'E')
		mlx_put_image_to_window(game->mlx, game->win,
			game->img_exit.img_ptr, x * TILE_SIZE, y * TILE_SIZE);
	else if (game->map.grid[y][x] == 'P')
		mlx_put_image_to_window(game->mlx, game->win,
			game->img_player.img_ptr, x * TILE_SIZE, y * TILE_SIZE);
}

void	render_map(t_game *game)
{
	int	x;
	int	y;

	y = 0;
	while (y < game->map.height)
	{
		x = 0;
		while (x < game->map.width)
		{
			render_tile(game, x, y);
			x++;
		}
		y++;
	}
}
