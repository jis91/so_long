/* ************************************************************************** */
/*                                                                            */
/*                                                         ::::::::           */
/*   utils.c                                             :+:    :+:           */
/*                                                      +:+                   */
/*   By: jstrasse <marvin@42.fr>                       +#+                    */
/*                                                    +#+                     */
/*   Created: 2026/05/26 17:29:31 by jstrasse       #+#    #+#                */
/*   Updated: 2026/05/26 17:29:36 by jstrasse       ########   odam.nl        */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	count_elements(t_game *game, int *p, int *e, int *c)
{
	int		x;
	int		y;

	x = 0;
	while (x < game->map.height)
	{
		y = 0;
		while (y < game->map.width)
		{
			if (game->map.grid [x][y] == 'P')
				(*p)++;
			if (game->map.grid [x][y] == 'E')
				(*e)++;
			if (game->map.grid [x][y] == 'C')
				(*c)++;
			y++;
		}
		x++;
	}
}

void	free_map(char **map, int height)
{
	int	y;

	if (!map)
		return ;
	y = 0;
	while (y < height)
	{
		free(map[y]);
		y++;
	}
	free(map);
}

void	error_exit(t_game *game, char *msg)
{
	if (game && game->map.grid)
		free_map(game->map.grid, game->map.height);
	ft_printf("%s\n", msg);
	exit(1);
}
