/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: thkumara <thkumara@student.42singapor>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/05 12:32:09 by thkumara          #+#    #+#             */
<<<<<<< HEAD:philo/philo_bk/utils.c
/*   Updated: 2025/04/05 13:43:31 by thkumara         ###   ########.fr       */
=======
/*   Updated: 2025/04/07 05:45:53 by thkumara         ###   ########.fr       */
>>>>>>> e5891a813949abebd8c57c0a514578fa46a294e2:philo/utils.c
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	check_input(int argc, char **argv)
{
	int	i;
	int	value;

	i = 1;
	while (i < argc)
	{
		value = ft_atoi(argv[i]);
		if (!ft_isnum(argv[i]))
		{
			printf("Input should be valid number\n");
			return (0);
		}
		if (value <= 0)
		{
			printf("Input should not have negative values or zero\n");
			return (0);
		}
		i++;
	}
	return (1);
}

int	ft_strcmp(const char *s1, const char *s2)
{
	while (*s1 || *s2 != '\0')
	{
		if (*s1 != *s2)
			return (*(unsigned char *)s1 - *(unsigned char *)s2);
		s1++;
		s2++;
	}
	return (0);
}

int	ft_isnum(char *str)
{
	int	i;

	i = 0;
	if (!str || str[0] == '\0')
		return (0);
	if (str[i] == '-' || str[i] == '+')
		i++;
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (0);
		i++;
	}
	return (1);
}

long long	current_time(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000LL + tv.tv_usec / 1000);
}

void	print_action(t_table *table, int id, char *action)
{
	if (!table)
	{
		printf("Error: print_action() received NULL table!\n");
		return ;
	}
<<<<<<< HEAD:philo/philo_bk/utils.c
	pthread_mutex_lock(&table->print_lock);
	if (table->simulation_running || ft_strcmp(action, "died") == 0)
		printf("[%lld] Philosopher %d %s\n", current_time(), id, action);
	pthread_mutex_unlock(&table->print_lock);
=======
	pthread_mutex_lock(&table->simulation_lock);
	if (table->simulation_running || ft_strcmp(action, "died") == 0)
	{
		pthread_mutex_lock(&table->print_lock);
		printf("%lld %d %s\n", current_time() - table->start_time, id, action);
		pthread_mutex_unlock(&table->print_lock);
	}
	pthread_mutex_unlock(&table->simulation_lock);
>>>>>>> e5891a813949abebd8c57c0a514578fa46a294e2:philo/utils.c
}
