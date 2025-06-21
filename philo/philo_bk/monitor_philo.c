/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor_philo.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: thkumara <thkumara@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/28 14:56:58 by thkumara          #+#    #+#             */
<<<<<<< HEAD:philo/philo_bk/monitor_philo.c
/*   Updated: 2025/04/05 14:01:22 by thkumara         ###   ########.fr       */
=======
/*   Updated: 2025/04/07 13:08:26 by thkumara         ###   ########.fr       */
>>>>>>> e5891a813949abebd8c57c0a514578fa46a294e2:philo/monitor_philo.c
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	ft_atoi(const char *nptr)
<<<<<<< HEAD:philo/philo_bk/monitor_philo.c
{
	size_t	i;
	int		num;
	int		sign;

	i = 0;
	num = 0;
	sign = 1;
	while (nptr[i] == 32 || (nptr[i] >= 9 && nptr[i] <= 13))
		i++;
	if (nptr[i] == '-' || nptr[i] == '+')
	{
		if (nptr[i] == '-')
			sign = -1;
		i++;
	}
	while (nptr[i] >= '0' && nptr[i] <= '9')
	{
		num = num * 10 + (nptr[i] - 48);
		i++;
	}
	return (sign * num);
}
void	clean_forks_philo(t_table *table)
{
	if (table->forks)
    {
		free(table->forks);
		table->forks = NULL;
	}
	if (table->philo)
    {
        free(table->philo);
        table->philo = NULL;
    }
}

void	philo_eaten_enough(t_table *table)
=======
>>>>>>> e5891a813949abebd8c57c0a514578fa46a294e2:philo/monitor_philo.c
{
	size_t	i;
	int		num;
	int		sign;

	i = 0;
	num = 0;
	sign = 1;
	while (nptr[i] == 32 || (nptr[i] >= 9 && nptr[i] <= 13))
		i++;
	if (nptr[i] == '-' || nptr[i] == '+')
	{
		if (nptr[i] == '-')
			sign = -1;
		i++;
	}
	while (nptr[i] >= '0' && nptr[i] <= '9')
	{
		num = num * 10 + (nptr[i] - 48);
		i++;
	}
	return (sign * num);
}

void	clean_forks_philo(t_table *table)
{
	if (table->forks)
	{
		free(table->forks);
		table->forks = NULL;
	}
	if (table->philo)
	{
		free(table->philo);
		table->philo = NULL;
	}
}

void	philo_eaten_enough(t_table *table, int eaten_enough, int i)
{
	if (!eaten_enough)
		return ;
	pthread_mutex_lock(&table->simulation_lock);
	if (eaten_enough && !table->philo[i].is_full)
	{
		table->philo[i].is_full = 1;
		table->finished_philos++;
	}
	pthread_mutex_unlock(&table->simulation_lock);
	if (table->finished_philos == table->no_of_philo)
	{
		print_action(table, -1,
			"All philosophers have eaten enough.Stop simulation.");
		table->simulation_running = 0;
	}
<<<<<<< HEAD:philo/philo_bk/monitor_philo.c
	pthread_mutex_unlock(&table->simulation_lock);
=======
>>>>>>> e5891a813949abebd8c57c0a514578fa46a294e2:philo/monitor_philo.c
}

void	check_philo_status(t_table	*table, int i)
{
	int			eaten_enough;
	long long	time_since_last_meal;

	pthread_mutex_lock(&table->simulation_lock);
	if (!table->simulation_running)
	{
		pthread_mutex_unlock(&table->simulation_lock);
<<<<<<< HEAD:philo/philo_bk/monitor_philo.c
        return;
	}
	pthread_mutex_lock(&table->meal_lock);
	while (table->philo[i].status == 1)
	{
		time_since_last_meal = current_time() - table->philo[i].last_meal_time;
		eaten_enough = (table->num_each_philo_must_eat > 0
				&& table->philo[i].eat_count == table->num_each_philo_must_eat);
		if (time_since_last_meal >= table->time_to_die)
		{
			print_action(table, table->philo[i].id, "died");
			table->simulation_running = 0;
			table->philo[i].status = 0;
			break;
		}
		else if (eaten_enough && !table->philo[i].is_full)
		{
			table->philo[i].is_full = 1;
			table->finished_philos++;
		}
	}
	pthread_mutex_unlock(&table->meal_lock);
	pthread_mutex_unlock(&table->simulation_lock);
	philo_eaten_enough(table);
=======
		return ;
	}
	pthread_mutex_unlock(&table->simulation_lock);
	pthread_mutex_lock(&table->meal_lock);
	time_since_last_meal = current_time() - table->philo[i].last_meal_time;
	eaten_enough = (table->num_each_philo_must_eat > 0
			&& table->philo[i].eat_count == table->num_each_philo_must_eat);
	if (time_since_last_meal >= table->time_to_die)
	{
		print_action(table, table->philo[i].id, "died");
		table->philo[i].status = 0;
		table->simulation_running = 0;
		pthread_mutex_unlock(&table->meal_lock);
		return ;
	}
	pthread_mutex_unlock(&table->meal_lock);
	philo_eaten_enough(table, eaten_enough, i);
>>>>>>> e5891a813949abebd8c57c0a514578fa46a294e2:philo/monitor_philo.c
}

void	*monitor_philosophers(void *arg)
{
	int			i;
	t_table		*table;

	table = (t_table *)arg;
	while (1)
	{
		pthread_mutex_lock(&table->simulation_lock);
		if (!table->simulation_running)
		{
			pthread_mutex_unlock(&table->simulation_lock);
			break ;
		}
		pthread_mutex_unlock(&table->simulation_lock);
		i = 0;
		while (i < table->no_of_philo)
		{
			check_philo_status(table, i);
			i++;
		}
		ft_usleep(5);
	}
	return (NULL);
}
