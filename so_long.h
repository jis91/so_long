/* ************************************************************************** */
/*                                                                            */
/*                                                         ::::::::           */
/*   so_long.h                                           :+:    :+:           */
/*                                                      +:+                   */
/*   By: jstrasse <marvin@42.fr>                       +#+                    */
/*                                                    +#+                     */
/*   Created: 2026/05/26 17:19:23 by jstrasse       #+#    #+#                */
/*   Updated: 2026/05/26 17:27:43 by jstrasse       ########   odam.nl        */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H

# include "mlx/mlx.h"
# include "libft/libft.h"
# include <fcntl.h>
# include <unistd.h>
# include <stdlib.h>
# include <stdio.h>

/* ── Tiles ── */
# define TILE_SIZE 64

/* ── Touches ── */
# define KEY_W     119
# define KEY_A     97
# define KEY_S     115
# define KEY_D     100
# define KEY_ESC   65307

/* ── Events ── */
# define EVENT_KEY_PRESS    2
# define EVENT_DESTROY      17

/* ── Textures ── */
typedef struct s_img
{
	void	*img_ptr;
	int		width;
	int		height;
}	t_img;

/* ── Map ── */
typedef struct s_map
{
	char	**grid;
	int		width;
	int		height;
	int		collectibles;
	int		exit_x;
	int		exit_y;
}	t_map;

/* ── Joueur ── */
typedef struct s_player
{
	int		x;
	int		y;
	int		moves;
	int		collected;
}	t_player;

/* ── Game ── */
typedef struct s_game
{
	void		*mlx;
	void		*win;
	t_map		map;
	t_player	player;
	t_img		img_wall;
	t_img		img_floor;
	t_img		img_collectible;
	t_img		img_exit;
	t_img		img_player;
}	t_game;

/* ── Parsing ── */
void	parse_map(t_game *game, char *filename);
void	validate_map(t_game *game);
void	flood_fill(char **map, int x, int y);
char	**copy_map(char **map, int height);

/* ── Init ── */
void	init_mlx(t_game *game);
void	load_textures(t_game *game);

/* ── Rendu ── */
void	render_map(t_game *game);

/* ── Events ── */
int		handle_key(int keycode, t_game *game);
int		close_game(t_game *game);
void	move_player(t_game *game, int dx, int dy);

/* ── Utils ── */
void	count_elements(t_game *game, int *p, int *e, int *c);
void	free_map(char **map, int height);
void	error_exit(t_game *game, char *msg);

#endif
