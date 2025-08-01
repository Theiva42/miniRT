/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: thkumara <thkumara@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/01 11:32:04 by thkumara          #+#    #+#             */
/*   Updated: 2025/08/01 16:20:41 by thkumara         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"
#include "parser.h"

void parse_camera(char **t, t_camera *c)
{
    if (!t[1] || !t[2] || !t[3])
        error_exit("Error: camera: missing parameters");
    c->loc = parse_vec3(t[1]);
    
}
void	parse_scene_file(const char *filename)
{
	int		fd;
	char	*line;
	char	**tokens;
    int     flag;

	fd = open(filename, O_RDONLY);
	if (fd < 0)
		error_exit("Failed to open .rt scene file");

    while ((line = readline(fd)) != NULL)
    {
		if (*line == '\0')
		{
			free(line);
			continue;
		}

		tokens = ft_split(line, ' ');
		if (!tokens || !tokens[0])
			error_exit("Failed to tokenize line");
        flag = 0;
		for (int i = 0; g_rules[i].key; i++)
		{
			if (strcmp(tokens[0], g_rules[i].key) == 0)
			{
				g_rules[i].fn(tokens, s, c);
				flag = 1;
				break;
			}
		}
		if (!flag)
			error_exit("Unknown identifier in scene");

		free_tokens(tokens);
		free(line);
	}
	close(fd);
}