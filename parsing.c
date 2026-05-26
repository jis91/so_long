/* ************************************************************************** */
/*                                                                            */
/*                                                         ::::::::           */
/*   parsing.c                                           :+:    :+:           */
/*                                                      +:+                   */
/*   By: jstrasse <marvin@42.fr>                       +#+                    */
/*                                                    +#+                     */
/*   Created: 2026/05/26 17:30:00 by jstrasse       #+#    #+#                */
/*   Updated: 2026/05/26 17:30:01 by jstrasse       ########   odam.nl        */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static int	check_extension(char *filename)
{
	int	len;

	len = ft_strlen(filename);
	if (len < 4 || ft_strncmp(filename + len - 4, ".ber", 4) != 0)
		return (0);
	return (1);
}

static char	*read_line_by_line(int fd)
{
	char	*map_str;
	char	*line;
	char	*tmp;

	map_str = ft_strdup("");
	line = get_next_line(fd);
	while (line)
	{
		tmp = ft_strjoin(map_str, line);
		free(map_str);
		free(line);
		map_str = tmp;
		line = get_next_line(fd);
	}
	return (map_str);
}

static void	find_player_exit_collectible(t_game *game)
{
	int	y;
	int	x;

	y = 0;
	while (y < game->map.height)
	{
		x = 0;
		while (x < game->map.width)
		{
			if (game->map.grid[y][x] == 'P')
			{
				game->player.x = x;
				game->player.y = y;
			}
			if (game->map.grid[y][x] == 'E')
			{
				game->map.exit_x = x;
				game->map.exit_y = y;
			}
			if (game->map.grid[y][x] == 'C')
				game->map.collectibles++;
			x++;
		}
		y++;
	}
}

void	parse_map(t_game *game, char *filename)
{
	int		fd;
	char	*map_str;

	if (!check_extension(filename))
		error_exit(game, "Error\nInvalid file extension (expected .ber)");
	fd = open(filename, O_RDONLY);
	if (fd < 0)
		error_exit(game, "Error\nCannot open map file");
	map_str = read_line_by_line(fd);
	close(fd);
	if (!map_str || map_str[0] == '\0')
		error_exit(game, "Error\nEmpty map file");
	game->map.grid = ft_split(map_str, '\n');
	free(map_str);
	if (!game->map.grid)
		error_exit(game, "Error\nMap parsing failed");
	game->map.height = 0;
	while (game->map.grid[game->map.height])
		game->map.height++;
	game->map.width = ft_strlen(game->map.grid[0]);
	find_player_exit_collectible(game);
}
