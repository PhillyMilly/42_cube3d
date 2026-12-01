/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbui-quo <tbui-quo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 18:45:32 by tbui-quo          #+#    #+#             */
/*   Updated: 2025/04/29 18:45:33 by tbui-quo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/parser.h"
#include "../includes/execution.h"

int	close_mlx(t_data *data)
{
	int	i;

	mlx_destroy_image(data->mlx, data->image.img);
	mlx_destroy_window(data->mlx, data->win);
	mlx_destroy_display(data->mlx);
	free(data->mlx);
	i = 0;
	while (i < 4)
	{
		free(data->textures[i]);
		i++;
	}
	if (data->map)
	{
		free_grid(data->map);
		data->map = NULL;
	}
	free(data->textures);
	exit (0);
}

int	parse_and_validate(char *filename, t_map *map,
			t_colors *colors, t_textures *textures)
{
	if (!detect_color(filename, colors))
		return (handle_error("Error: Failed to extract colors.", map,
				textures, 2));
	if (!detect_textures(filename, textures))
		return (handle_error("Error: Failed to extract textures.", map,
				textures, 3));
	if (!extract_map(filename, map))
		return (handle_error("Error: Failed to extract map.", map,
				textures, 4));
	if (!read_map_file("temp_map.cub", map))
		return (handle_error("Error: Failed to read temp map file.", map,
				textures, 5));
	return (0);
}

int	main(int argc, char *argv[])
{
	t_map		map;
	t_colors	colors;
	t_textures	textures;
	t_data		data;

	if (argc != 2)
		return (-1);
	if (!is_cub_file(argv[1]))
		return (-2);
	set_parser_default_values(&map, &textures);
	if (parse_and_validate(argv[1], &map, &colors, &textures) != 0)
		return (1);
	data.mlx = mlx_init();
	if (!data.mlx)
		return (1);
	init_data(&data, &map, &colors, &textures);
	mlx_hook(data.win, 17, 1L << 17, close_mlx, &data);
	mlx_hook(data.win, 2, 1L << 0, key_press, &data);
	mlx_hook(data.win, 3, 1L << 1, key_release, &data);
	mlx_loop_hook(data.mlx, render, &data);
	mlx_loop(data.mlx);
	parser_cleanup(&map, &textures);
}
