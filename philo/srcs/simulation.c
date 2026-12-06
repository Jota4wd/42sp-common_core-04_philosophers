/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulation.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-cad <jose-cad@student.42sp.org.b      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/10 13:36:31 by jose-cad          #+#    #+#             */
/*   Updated: 2026/01/10 13:36:34 by jose-cad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/*
** Todas as threads esperam o mesmo start_time, marcado um pouco no futuro,
** para que a criação sequencial não dê vantagem às primeiras.
*/
static void	set_start_time(t_table *table)
{
	int	i;

	table->data.start_time = get_time_us() + 1000
		+ table->data.nb_philos * 50L;
	i = 0;
	while (i < table->data.nb_philos)
	{
		table->philos[i].last_meal = table->data.start_time;
		i++;
	}
}

int	start_simulation(t_table *table)
{
	int	created;
	int	i;

	set_start_time(table);
	if (pthread_create(&table->monitor, NULL, monitor_routine, table) != 0)
		return (error_exit("Thread creation failed"), 1);
	created = 0;
	while (created < table->data.nb_philos
		&& pthread_create(&table->philos[created].thread, NULL,
			philo_routine, &table->philos[created]) == 0)
		created++;
	if (created < table->data.nb_philos)
	{
		error_exit("Thread creation failed");
		stop_simulation(&table->data);
	}
	i = 0;
	while (i < created)
		pthread_join(table->philos[i++].thread, NULL);
	pthread_join(table->monitor, NULL);
	return (created < table->data.nb_philos);
}

void	cleanup(t_table *table)
{
	int	i;

	i = 0;
	while (i < table->data.nb_philos)
	{
		pthread_mutex_destroy(&table->forks[i]);
		pthread_mutex_destroy(&table->meal_locks[i]);
		i++;
	}
	pthread_mutex_destroy(&table->data.stop_lock);
	pthread_mutex_destroy(&table->data.print_lock);
	free(table->philos);
	free(table->forks);
	free(table->meal_locks);
}
