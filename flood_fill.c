/* ************************************************************************** */
/*                                                                            */
/*                                                         ::::::::           */
/*   flood_fill.c                                        :+:    :+:           */
/*                                                      +:+                   */
/*   By: jstrasse <marvin@42.fr>                       +#+                    */
/*                                                    +#+                     */
/*   Created: 2026/05/26 17:27:58 by jstrasse       #+#    #+#                */
/*   Updated: 2026/05/26 17:27:59 by jstrasse       ########   odam.nl        */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

char	**copy_map(char **grid, int height)
{
	char	**copy;
	int		y;

	copy = malloc(sizeof(char *) * (height + 1));
	if (!copy)
		return (NULL);
	y = 0;
	while (y < height)
	{
		copy[y] = ft_strdup(grid[y]);
		if (!copy[y])
			return (NULL);
		y++;
	}
	copy[height] = NULL;
	return (copy);
}

void	flood_fill(char **map, int x, int y)
{
	if (map[y][x] == '1' || map[y][x] == 'F')
		return ;
	map[y][x] = 'F';
	flood_fill(map, x + 1, y);
	flood_fill(map, x - 1, y);
	flood_fill(map, x, y + 1);
	flood_fill(map, x, y - 1);
}
