/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-cad <jose-cad@student.42sp.org.b      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/10 13:38:20 by jose-cad          #+#    #+#             */
/*   Updated: 2026/01/10 13:38:23 by jose-cad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo_bonus.h"

static void	unlink_semaphores(void)
{
	sem_unlink(SEM_FORKS);
	sem_unlink(SEM_SEATS);
	sem_unlink(SEM_PRINT);
	sem_unlink(SEM_FULL);
	sem_unlink(SEM_STOP);
}

/*
** Os nomes são removidos logo após abrir: os semáforos continuam vivos
** pelos descritores herdados no fork e nada sobra em /dev/shm.
*/
int	open_semaphores(t_philo *ph)
{
	unlink_semaphores();
	ph->forks = sem_open(SEM_FORKS, O_CREAT | O_EXCL, 0600, ph->nb_philos);
	ph->seats = sem_open(SEM_SEATS, O_CREAT | O_EXCL, 0600,
			ph->nb_philos / 2 + (ph->nb_philos == 1));
	ph->print = sem_open(SEM_PRINT, O_CREAT | O_EXCL, 0600, 1);
	ph->full = sem_open(SEM_FULL, O_CREAT | O_EXCL, 0600, 0);
	ph->stop = sem_open(SEM_STOP, O_CREAT | O_EXCL, 0600, 0);
	unlink_semaphores();
	if (ph->forks == SEM_FAILED || ph->seats == SEM_FAILED
		|| ph->print == SEM_FAILED || ph->full == SEM_FAILED
		|| ph->stop == SEM_FAILED)
		return (1);
	return (0);
}

int	open_meal_semaphore(t_philo *ph)
{
	char	name[32];
	int		len;

	len = 0;
	while (SEM_MEAL[len])
	{
		name[len] = SEM_MEAL[len];
		len++;
	}
	len += put_nbr(name + len, ph->id);
	name[len] = '\0';
	sem_unlink(name);
	ph->meal = sem_open(name, O_CREAT | O_EXCL, 0600, 1);
	sem_unlink(name);
	return (ph->meal == SEM_FAILED);
}

void	close_semaphores(t_philo *ph)
{
	if (ph->forks != SEM_FAILED)
		sem_close(ph->forks);
	if (ph->seats != SEM_FAILED)
		sem_close(ph->seats);
	if (ph->print != SEM_FAILED)
		sem_close(ph->print);
	if (ph->full != SEM_FAILED)
		sem_close(ph->full);
	if (ph->stop != SEM_FAILED)
		sem_close(ph->stop);
	if (ph->meal != SEM_FAILED)
		sem_close(ph->meal);
}
