/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   actions.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-cad <jose-cad@student.42sp.org.b      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/10 13:36:23 by jose-cad          #+#    #+#             */
/*   Updated: 2026/01/10 13:36:26 by jose-cad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	think(t_philo *philo)
{
	print_msg(philo, "is thinking");
}

void	take_forks(t_philo *philo)
{
	pthread_mutex_t	*first;
	pthread_mutex_t	*second;

	if (philo->left_fork < philo->right_fork)
	{
		first = philo->left_fork;
		second = philo->right_fork;
	}
	else
	{
		first = philo->right_fork;
		second = philo->left_fork;
	}
	pthread_mutex_lock(first);
	print_msg(philo, "has taken a fork");
	pthread_mutex_lock(second);
	print_msg(philo, "has taken a fork");
}

void	eat(t_philo *philo)
{
	pthread_mutex_lock(philo->meal_lock);
	philo->last_meal = get_time_us();
	philo->meals_eaten++;
	pthread_mutex_unlock(philo->meal_lock);
	print_msg(philo, "is eating");
	sleep_ms(philo->data->time_to_eat / 1000, philo->data);
	pthread_mutex_unlock(philo->right_fork);
	pthread_mutex_unlock(philo->left_fork);
}

void	philo_sleep(t_philo *philo)
{
	print_msg(philo, "is sleeping");
	sleep_ms(philo->data->time_to_sleep / 1000, philo->data);
}
