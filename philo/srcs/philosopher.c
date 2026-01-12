/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosopher.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-cad <jose-cad@student.42sp.org.b      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/10 13:36:23 by jose-cad          #+#    #+#             */
/*   Updated: 2026/01/10 13:36:26 by jose-cad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	*philo_routine(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	if (philo->index % 2 == 0)
		usleep(philo->data->time_to_eat);
	while (!is_stopped(philo->data))
	{
		think(philo);
		take_forks(philo);
		eat(philo);
		if (is_stopped(philo->data))
			break ;
		if (philo->data->must_eat_count != -1
			&& philo->meals_eaten >= philo->data->must_eat_count)
			break ;
		philo_sleep(philo);
		if (philo->index % 2 == 0)
			usleep(100);
	}
	return (NULL);
}
