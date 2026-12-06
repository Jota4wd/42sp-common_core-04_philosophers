/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-cad <jose-cad@student.42sp.org.b      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/10 13:36:05 by jose-cad          #+#    #+#             */
/*   Updated: 2026/01/10 13:36:10 by jose-cad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/*
** Chamada sempre com o meal_lock do filósofo travado: enquanto a morte é
** decidida e anunciada, ele não consegue começar a comer.
*/
void	announce_death(t_data *data, int index)
{
	pthread_mutex_lock(&data->print_lock);
	if (!is_stopped(data))
	{
		stop_simulation(data);
		printf("%ld %d died\n",
			(get_time_us() - data->start_time) / 1000, index + 1);
	}
	pthread_mutex_unlock(&data->print_lock);
}

static bool	check_philos(t_table *table)
{
	int		i;
	int		full;
	t_philo	*philo;

	i = 0;
	full = 0;
	while (i < table->data.nb_philos)
	{
		philo = &table->philos[i];
		pthread_mutex_lock(philo->meal_lock);
		if (get_time_us() - philo->last_meal >= table->data.time_to_die)
			return (announce_death(&table->data, i),
				pthread_mutex_unlock(philo->meal_lock), true);
		if (philo->meals_eaten >= table->data.must_eat_count)
			full++;
		pthread_mutex_unlock(philo->meal_lock);
		i++;
	}
	if (table->data.must_eat_count != -1 && full == table->data.nb_philos)
		return (stop_simulation(&table->data), true);
	return (false);
}

void	*monitor_routine(void *arg)
{
	t_table	*table;

	table = (t_table *)arg;
	while (!is_stopped(&table->data) && !check_philos(table))
		usleep(500);
	return (NULL);
}
