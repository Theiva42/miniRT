/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: thkumara <thkumara@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/01 12:07:33 by thkumara          #+#    #+#             */
/*   Updated: 2025/08/01 13:19:08 by thkumara         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "minirt.h"

int	main(int argc, char **argv)
{
    int file_len;
    
    if (argc != 2)
	{
		ft_printf("Error: .rt scene file not provided.\n");
		return (EXIT_FAILURE);
	}
	file_len = ft_strlen(argv[1]);
	if (!ft_strnstr(&argv[1][file_len - 3], ".rt", 3))
	{
		ft_printf("Error: Invalid scene file provided.\n");
		return (0);
	}
    parse_scene_file(&argv[1]);
    return (EXIT_SUCCESS);
}