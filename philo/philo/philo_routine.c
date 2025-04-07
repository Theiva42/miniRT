/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_routine.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: thkumara <thkumara@student.42singapor>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/28 16:20:02 by thkumara          #+#    #+#             */
/*   Updated: 2025/04/07 06:34:48 by thkumara         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	cleanup_simulation(t_table *table)
{
	int		i;
	int		join_result;

	if (!table || !table->forks || !table->philo)
		return ;
	i = 0;
	while (i < table->no_of_philo)
	{
		if (table->philo[i].thread == 1)
		{
			join_result = pthread_join(table->philo[i].thread, NULL);
			if (join_result != 0)
				printf("Error joining thread %d: %s\n",
					i, strerror(join_result));
		}
		i++;
	}
	i = 0;
	while (i < table->no_of_philo)
		pthread_mutex_destroy(&table->forks[i++]);
	pthread_mutex_destroy(&table->print_lock);
	pthread_mutex_destroy(&table->meal_lock);
	pthread_mutex_destroy(&table->simulation_lock);
	pthread_mutex_destroy(&table->finished_lock);
	clean_forks_philo(table);
}

void	one_philo(t_philo *philo, t_table *table)
{
	pthread_mutex_lock(philo->left_fork);
	print_action(table, philo->id, "picked up left fork");
	print_action(table, philo->id, "died");
	pthread_mutex_unlock(philo->left_fork);
	philo->status = 0;
	table->simulation_running = 0;
	cleanup_simulation(table);
	exit(0);
}

void	philo_eat(t_philo *philo, t_table *table)
{
	pthread_mutex_lock(&table->meal_lock);
	philo->eat_count++;
	philo->last_meal_time = current_time();
	pthread_mutex_unlock(&table->meal_lock);
	print_action(table, philo->id, "is eating");
	ft_usleep(table->time_to_eat);
	pthread_mutex_lock(&table->meal_lock);
	philo->status = 1;
	pthread_mutex_unlock(&table->meal_lock);
}

void	philo_no_odd_even(t_philo *philo, t_table *table)
{
	if (philo->id % 2 != 0)
		ft_usleep(1);
	if (philo->id % 2 == 0)
	{
		pthread_mutex_lock(philo->left_fork);
		print_action(table, philo->id, "picked up left fork");
		pthread_mutex_lock(philo->right_fork);
		print_action(table, philo->id, "picked up right fork");
		philo_eat(philo, table);
		pthread_mutex_unlock(philo->right_fork);
		pthread_mutex_unlock(philo->left_fork);
	}
	else
	{
		pthread_mutex_lock(philo->right_fork);
		print_action(table, philo->id, "picked up right fork");
		pthread_mutex_lock(philo->left_fork);
		print_action(table, philo->id, "picked up left fork");
		philo_eat(philo, table);
		pthread_mutex_unlock(philo->left_fork);
		pthread_mutex_unlock(philo->right_fork);
	}
}

void	*philosopher_routine(void *arg)
{
	t_philo	*philo;
	t_table	*table;

	philo = (t_philo *)arg;
	table = philo->table;
	if (table->no_of_philo == 1)
		one_philo(philo, table);
	while (1)
	{
		pthread_mutex_lock(&table->simulation_lock);
		if (!table->simulation_running)
		{
			pthread_mutex_unlock(&table->simulation_lock);
			break ;
		}
		pthread_mutex_unlock(&table->simulation_lock);
		print_action(table, philo->id, "is thinking");
		philo_no_odd_even(philo, table);
		print_action(table, philo->id, "is sleeping");
		ft_usleep(table->time_to_sleep);
	}
	return (NULL);
}
