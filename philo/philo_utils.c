/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: thkumara <thkumara@student.42singapor>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/07 05:47:32 by thkumara          #+#    #+#             */
/*   Updated: 2025/04/07 05:47:32 by thkumara         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	ft_usleep(size_t millisecond)
{
	size_t	start_time;

	start_time = current_time();
	while ((current_time() - start_time) < millisecond)
		usleep(100);
	return (0);
}
