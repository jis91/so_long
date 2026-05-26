/* ************************************************************************** */
/*                                                                            */
/*                                                         ::::::::           */
/*   so_long.c                                           :+:    :+:           */
/*                                                      +:+                   */
/*   By: jstrasse <marvin@42.fr>                       +#+                    */
/*                                                    +#+                     */
/*   Created: 2026/05/26 17:28:21 by jstrasse       #+#    #+#                */
/*   Updated: 2026/05/26 17:29:16 by jstrasse       ########   odam.nl        */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	main(int argc, char **argv)
{
	t_game	game;

	if (argc != 2)
		error_exit(NULL, "You have to specify which <map.ber> as an argument");
	ft_memset(&game, 0, sizeof(t_game));
	parse_map(&game, argv[1]);
	validate_map(&game);
	init_mlx(&game);
	load_textures(&game);
	render_map(&game);
	mlx_hook(game.win, EVENT_KEY_PRESS, 0, handle_key, &game);
	mlx_hook(game.win, EVENT_DESTROY, 0, handle_close, &game);
	mlx_loop(game.mlx);
	return (0);
}
