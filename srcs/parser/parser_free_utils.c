/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_free_utils.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbui-quo <tbui-quo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 18:42:45 by tbui-quo          #+#    #+#             */
/*   Updated: 2025/04/29 18:42:46 by tbui-quo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/parser.h"

int	handle_error(const char *message, t_map *map,
	t_textures *textures, int code)
{
	perror(message);
	parser_cleanup(map, textures);
	return (code);
}

void	free_grid(char **grid)
{
	size_t	row;

	row = 0;
	if (!grid)
		return ;
	while (grid[row])
	{
		free(grid[row]);
		row++;
	}
	free(grid);
}

bool	handle_texture_error_and_clean(char *line, int fd)
{
	if (line)
		free(line);
	if (fd >= 0)
		close(fd);
	return (false);
}

void	free_textures(t_textures *textures)
{
	if (!textures)
		return ;
	if (textures->no_texture)
		free(textures->no_texture);
	if (textures->so_texture)
		free(textures->so_texture);
	if (textures->we_texture)
		free(textures->we_texture);
	if (textures->ea_texture)
		free(textures->ea_texture);
	textures->no_texture = NULL;
	textures->so_texture = NULL;
	textures->we_texture = NULL;
	textures->ea_texture = NULL;
}

void	parser_cleanup(t_map *map, t_textures *textures)
{
	if (map && map->grid)
	{
		free_grid(map->grid);
		map->grid = NULL;
	}
	free_textures(textures);
}
