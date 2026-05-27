/* ************************************************************************** */
/*                                                                            */
/*                                                         ::::::::           */
/*   events.c                                            :+:    :+:           */
/*                                                      +:+                   */
/*   By: jstrasse <marvin@42.fr>                       +#+                    */
/*                                                    +#+                     */
/*   Created: 2026/05/26 17:16:00 by jstrasse       #+#    #+#                */
/*   Updated: 2026/05/26 17:17:10 by jstrasse       ########   odam.nl        */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	check_win(t_game *game)
{
	if (game->map.grid[game->player.y][game->player.x] == 'E'
		&& game->player.collected == game->map.collectibles)
	{
		ft_printf("You win! Moves: %d\n", game->player.moves);
		close_game(game);
	}
}

void	move_player(t_game *game, int dx, int dy)
{
	int	new_x;
	int	new_y;

	new_x = game->player.x + dx;
	new_y = game->player.y + dy;
	if (game->map.grid[new_y][new_x] == '1')
		return ;
	if (game->map.grid[new_y][new_x] == 'C')
		game->player.collected++;
	game->map.grid[game->player.y][game->player.x] = '0';
	game->player.x = new_x;
	game->player.y = new_y;
	if (game->map.grid[new_y][new_x] != 'E')
		game->map.grid[new_y][new_x] = 'P';
	game->player.moves++;
	ft_printf("Moves: %d\n", game->player.moves);
	render_map(game);
	check_win(game);
}

int	handle_key(int keycode, t_game *game)
{
	if (keycode == KEY_ESC)
		close_game(game);
	else if (keycode == KEY_W)
		move_player(game, 0, -1);
	else if (keycode == KEY_S)
		move_player(game, 0, 1);
	else if (keycode == KEY_A)
		move_player(game, -1, 0);
	else if (keycode == KEY_D)
		move_player(game, 1, 0);
	return (0);
}

int	close_game(t_game *game)
{
	free_map(game->map.grid, game->map.height);
	mlx_destroy_window(game->mlx, game->win);
	mlx_destroy_display(game->mlx);
	free(game->mlx);
	exit(0);
}
