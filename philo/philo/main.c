/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: thkumara <thkumara@student.42singapor>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/03 15:15:12 by thkumara          #+#    #+#             */
/*   Updated: 2025/04/05 22:59:39 by thkumara         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	start_simulation(int argc, char **argv)
{
	t_table		table;

	table.no_of_philo = ft_atoi(argv[1]);
	table.time_to_die = ft_atoi(argv[2]);
	table.time_to_eat = ft_atoi(argv[3]);
	table.time_to_sleep = ft_atoi(argv[4]);
	table.num_each_philo_must_eat = 0;
	if (argc == 6)
		table.num_each_philo_must_eat = ft_atoi(argv[5]);
	init_table(&table);
	init_forks(&table);
	init_philo(&table);
	create_thread(&table);
	cleanup_simulation(&table);
}

int	main(int argc, char **argv)
{
	if (argc != 5 && argc != 6)
	{
		printf("Input Format is incorect\n");
		printf("Format: ./philo <num_philo> <time_to_die> <time_to_eat>");
		printf("<time_to_sleep>[num_times_each_philo_must_eat]\n");
		return (1);
	}
	if (check_input(argc, argv) == 0)
		return (0);
	start_simulation(argc, argv);
	return (0);
}
