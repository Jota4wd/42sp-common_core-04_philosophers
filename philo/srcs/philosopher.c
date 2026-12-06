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

static void	*lonely_philo(t_philo *philo)
{
	pthread_mutex_lock(philo->left_fork);
	print_msg(philo, "has taken a fork");
	while (!is_stopped(philo->data))
		usleep(500);
	pthread_mutex_unlock(philo->left_fork);
	return (NULL);
}

void	*philo_routine(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	sleep_us(philo->data->start_time - get_time_us(), philo->data);
	if (philo->data->nb_philos == 1)
		return (lonely_philo(philo));
	if (philo->index % 2 == 1)
	{
		print_msg(philo, "is thinking");
		sleep_us(philo->data->time_to_eat, philo->data);
	}
	while (!is_stopped(philo->data))
	{
		take_forks(philo);
		eat(philo);
		philo_sleep(philo);
		think(philo);
	}
	return (NULL);
}
