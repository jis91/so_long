/* ************************************************************************** */
/*                                                                            */
/*                                                         ::::::::           */
/*   validation.c                                        :+:    :+:           */
/*                                                      +:+                   */
/*   By: jstrasse <marvin@42.fr>                       +#+                    */
/*                                                    +#+                     */
/*   Created: 2026/05/26 17:30:09 by jstrasse       #+#    #+#                */
/*   Updated: 2026/05/26 17:30:11 by jstrasse       ########   odam.nl        */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	check_shape(t_game *game)
{
	int	y;

	y = 0;
	while (y < game->map.height)
	{
		if ((int)ft_strlen(game->map.grid[y]) != game->map.width)
			error_exit(game, "Error\nMap is not rectangular");
		y++;
	}
}

static void	check_walls(t_game *game)
{
	int	x;
	int	last_row;

	last_row = game->map.height - 1;
	x = 0;
	while (x < game->map.width)
	{
		if (game->map.grid[0][x] != '1')
			error_exit(game, "Error\nMap not surrounded by walls");
		if (game->map.grid[last_row][x] != '1')
			error_exit(game, "Error\nMap not surrounded by walls");
		x++;
	}
	x = 0;
	while (x < game->map.height)
	{
		if (game->map.grid[x][0] != '1')
			error_exit(game, "Error\nMap not surrounded by walls");
		if (game->map.grid[x][game->map.width - 1] != '1')
			error_exit(game, "Error\nMap not surrounded by walls");
		x++;
	}
}

static void	check_elements(t_game *game)
{
	int	p_count;
	int	e_count;
	int	c_count;
	int	y;
	int	x;

	p_count = 0;
	e_count = 0;
	c_count = 0;
	y = 0;
	while (y < game->map.height)
	{
		x = 0;
		while (x < game->map.width)
		{
			if (game->map.grid[y][x] == 'P')
				p_count++;
			if (game->map.grid[y][x] == 'E')
				e_count++;
			if (game->map.grid[y][x] == 'C')
				c_count++;
			x++;
		}
		y++;
	}
	if (p_count != 1 || e_count != 1 || c_count < 1)
		error_exit(game, "Error\nInvalid number of P, E or C");
}

static void	check_path(t_game *game)
{
	char	**copy;
	int		y;
	int		x;

	copy = copy_map(game->map.grid, game->map.height);
	if (!copy)
		error_exit(game, "Error\nMemory allocation failed");
	flood_fill(copy, game->player.x, game->player.y);
	y = 0;
	while (y < game->map.height)
	{
		x = 0;
		while (x < game->map.width)
		{
			if (copy[y][x] == 'C' || copy[y][x] == 'E')
				error_exit(game, "Error\nNo valid path to all elements");
			x++;
		}
		y++;
	}
	free_map(copy, game->map.height);
}

void	validate_map(t_game *game)
{
	check_shape(game);
	check_walls(game);
	check_elements(game);
	check_path(game);
}
