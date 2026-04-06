#include "so_long.h"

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