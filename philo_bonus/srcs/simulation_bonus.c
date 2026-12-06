/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulation_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-cad <jose-cad@student.42sp.org.b      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/10 13:40:10 by jose-cad          #+#    #+#             */
/*   Updated: 2026/01/10 13:40:16 by jose-cad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo_bonus.h"

/*
** Chamada com o semáforo meal travado. Segura o print para sempre (ninguém
** mais escreve depois do "died") e avisa o pai, que encerra todos.
*/
void	announce_death(t_philo *ph)
{
	sem_wait(ph->print);
	write_status(ph, "died");
	sem_post(ph->stop);
}

/*
** O prazo só avança (cada refeição o empurra para frente), então dormir
** metade do tempo restante nunca atrasa a detecção: poupa CPU longe do
** prazo e checa a cada 0,1 ms perto dele.
*/
static void	*monitor_routine(void *arg)
{
	t_philo	*ph;
	long	remaining;

	ph = (t_philo *)arg;
	while (1)
	{
		sem_wait(ph->meal);
		remaining = ph->last_meal + ph->time_to_die - get_time_us();
		if (remaining <= 0)
			break ;
		sem_post(ph->meal);
		if (remaining > 1000000)
			usleep(500000);
		else if (remaining > 1000)
			usleep(remaining / 2);
		else
			usleep(100);
	}
	announce_death(ph);
	sem_post(ph->meal);
	return (NULL);
}

static void	philo_loop(t_philo *ph)
{
	precise_sleep(ph->start_time - get_time_us());
	if (ph->id % 2 == 0)
	{
		print_status(ph, "is thinking");
		precise_sleep(ph->time_to_eat);
	}
	while (1)
	{
		eat(ph);
		if (ph->meals == ph->must_eat)
			sem_post(ph->full);
		print_status(ph, "is sleeping");
		precise_sleep(ph->time_to_sleep);
		print_status(ph, "is thinking");
		precise_sleep(ph->think_time);
	}
}

/*
** O filho nunca termina sozinho: segue o ciclo até o pai encerrá-lo, seja
** por uma morte (stop) ou porque todos já comeram o suficiente (full).
*/
void	philo_process(t_philo *ph, int id)
{
	pthread_t	monitor;

	ph->id = id;
	ph->last_meal = ph->start_time;
	free(ph->pids);
	ph->pids = NULL;
	if (open_meal_semaphore(ph) != 0
		|| pthread_create(&monitor, NULL, monitor_routine, ph) != 0)
	{
		error_msg("Philosopher setup failed");
		sem_post(ph->stop);
		close_semaphores(ph);
		exit(2);
	}
	pthread_detach(monitor);
	philo_loop(ph);
}
