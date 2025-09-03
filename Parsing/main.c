/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: thkumara <thkumara@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/01 12:07:33 by thkumara          #+#    #+#             */
/*   Updated: 2025/09/03 18:41:22 by thkumara         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "minirt.h"

char	*ft_strnstr(const char *big, const char *little, size_t len)
{
	size_t	i;
	size_t	j;

	i = 0;
	if (little[i] == '\0')
		return ((char *)&big[i]);
	while (i < len && big[i] != '\0')
	{
		j = 0;
		while (i + j < len && big[i + j] == little[j])
		{
			if (little[j + 1] == '\0')
				return ((char *)&big[i]);
			j++;
		}
		i++;
	}
	return (NULL);
}

int	main(int argc, char **argv)
{
    int file_len;
    
    if (argc != 2)
	{
		printf("Error: .rt scene file not provided.\n");
		return (EXIT_FAILURE);
	}
	file_len = ft_strlen(argv[1]);
	if (!ft_strnstr(&argv[1][file_len - 3], ".rt", 3))
	{
		printf("Error: Invalid scene file provided.\n");
		return (0);
	}
    parse_scene_file(argv[1], NULL, NULL);
    return (EXIT_SUCCESS);
}