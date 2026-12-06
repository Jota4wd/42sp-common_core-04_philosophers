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
	sleep_us(philo->data->think_time, philo->data);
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

/*
** A refeição só começa sob meal_lock: se o prazo já estourou, o filósofo
** morre aqui mesmo e nunca chega a comer depois de morto.
*/
void	eat(t_philo *philo)
{
	long	now;

	pthread_mutex_lock(philo->meal_lock);
	now = get_time_us();
	if (now - philo->last_meal >= philo->data->time_to_die)
		announce_death(philo->data, philo->index);
	else
	{
		philo->last_meal = now;
		philo->meals_eaten++;
	}
	pthread_mutex_unlock(philo->meal_lock);
	print_msg(philo, "is eating");
	sleep_us(philo->data->time_to_eat, philo->data);
	pthread_mutex_unlock(philo->right_fork);
	pthread_mutex_unlock(philo->left_fork);
}

void	philo_sleep(t_philo *philo)
{
	print_msg(philo, "is sleeping");
	sleep_us(philo->data->time_to_sleep, philo->data);
}
