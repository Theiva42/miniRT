/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: thkumara <thkumara@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/03 15:24:44 by thkumara          #+#    #+#             */
/*   Updated: 2025/03/25 16:11:42 by thkumara         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	init_table(t_table *table)
{
	table->forks = malloc(sizeof(pthread_mutex_t) * table->no_of_philo);
	if (!table->forks)
	{
		printf("Memory allocation failed\n");
		return ;
	}
	table->philo = malloc(sizeof(t_philo) * table->no_of_philo);
	if (!table->philo)
	{
		printf("Memory allocation failed\n");
		free(table->forks);
		return ;
	}
	pthread_mutex_init(&table->print_lock, NULL);
	pthread_mutex_init(&table->meal_lock, NULL);
	pthread_mutex_init(&table->simulation_lock, NULL);
	pthread_mutex_init(&table->finished_lock, NULL);
	table->simulation_running = 1;
	table->finished_philos = 0;
	table->start_time = current_time();
}

void	init_forks(t_table *table)
{
	int		i;

	i = 0;
	while (i < table->no_of_philo)
	{
		pthread_mutex_init(&table->forks[i], NULL);
		i++;
	}
}

void	init_philo(t_table *table)
{
	int			i;

	i = 0;
	while (i < table->no_of_philo)
	{
		table->philo[i].id = i + 1;
		table->philo[i].eat_count = 0;
		table->philo[i].is_full = 0;
		table->philo[i].status = 0;
		table->philo[i].left_fork = &table->forks[i];
		table->philo[i].right_fork = &table->forks[(i + 1)
			% table->no_of_philo];
		table->philo[i].table = table;
		table->philo[i].last_meal_time = current_time();
		memset(&table->philo[i].thread, 0, sizeof(pthread_t));
		i++;
	}
}

void	join_thread(t_table	*table, pthread_t monitor_thread)
{
	int	i;

	i = 0;
	while (i < table->no_of_philo)
	{
		if (pthread_join(table->philo[i].thread, NULL) != 0)
		{
			printf("Error joining philosopher thread %d\n", i);
			return ;
		}
		i++;
	}
	if (pthread_join(monitor_thread, NULL) != 0)
	{
		printf("Error joining monitor thread\n");
		return ;
	}
}

void	create_thread(t_table	*table)
{
	int			i;
	pthread_t	monitor_thread;

	i = 0;
	while (i < table->no_of_philo)
	{
		if (pthread_create(&table->philo[i].thread,
				NULL, philosopher_routine, (void *)&table->philo[i]) != 0)
		{
			printf("Error: Failed to create philosopher thread %d\n", i + 1);
			table->philo[i].thread = 0;
			return ;
		}
		i++;
	}
	ft_usleep(10);
	if (table->no_of_philo == 1)
		return ;
	if (pthread_create(&monitor_thread, NULL,
			monitor_philosophers, (void *)table) != 0)
	{
		printf("Error: Failed to create monitor thread\n");
		return ;
	}
	join_thread(table, monitor_thread);
}
