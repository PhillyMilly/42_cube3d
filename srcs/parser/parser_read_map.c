/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_read_map.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbui-quo <tbui-quo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 18:43:05 by tbui-quo          #+#    #+#             */
/*   Updated: 2025/04/29 18:43:06 by tbui-quo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/parser.h"

void	init_grid_state(t_grid_state	*state)
{
	state->width = 0;
	state->row = 0;
	state->empty_lines = 0;
}

bool	update_width_or_cleanup(char *file, t_grid_state *state,
t_map *map, char *line)
{
	state->width = count_width(file, state->row + state->empty_lines);
	if (state->width == 0)
	{
		free(line);
		return (false);
	}
	if (state->width > map->max_width)
		map->max_width = state->width;
	return (true);
}

char	**create_grid(char *file, t_map *map)
{
	char			**grid;
	int				fd;
	char			*line;
	t_grid_state	state;

	if (!init_map_height(file, map))
		return (NULL);
	grid = malloc((map->max_height + 1) * sizeof(char *));
	if (!grid)
		return (perror("Memory allocation failed"), NULL);
	fd = open_input_file(file);
	init_grid_state(&state);
	while (state.row < map->max_height)
	{
		line = skip_empty_lines(fd, &state.empty_lines);
		if (!line)
			return (free(grid), NULL);
		if (!update_width_or_cleanup(file, &state, map, line))
			return (NULL);
		grid[state.row] = trim_space_and_copy(line, state.width);
		free(line);
		state.row++;
	}
	grid[state.row] = NULL;
	return (close(fd), grid);
}

bool	read_map_file(char *file_name, t_map *map)
{
	char	**map_copy;

	if (has_valid_characters_only(file_name) == false)
		return (printf("detected invalid characters\n"), false);
	map->grid = create_grid(file_name, map);
	if (map->grid == NULL)
		return (printf("Map grip is NULL \n"), false);
	detect_player_pos(map);
	map_copy = copy_grid(map->grid, map->max_height);
	if (!map_copy)
		return (printf("Failed to allocate memory for map copy\n"), false);
	if (reached_boundary(map, map_copy, map->player_y, map->player_x) == true)
	{
		free_grid(map_copy);
		return (printf("Map is open therefore invalid \n"), false);
	}
	free_grid(map_copy);
	return (true);
}
