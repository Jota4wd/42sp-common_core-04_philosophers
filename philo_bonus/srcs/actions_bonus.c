/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   actions_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-cad <jose-cad@student.42sp.org.b      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/10 13:38:14 by jose-cad          #+#    #+#             */
/*   Updated: 2026/01/10 13:38:16 by jose-cad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo_bonus.h"

/*
** seats (n / 2) limita quantos disputam o monte de garfos ao mesmo tempo:
** quem senta sempre encontra dois garfos livres, então não há deadlock.
** A refeição começa sob o semáforo meal: se o prazo já estourou, o
** filósofo morre aqui e nunca come depois de morto (o print fica preso).
*/
void	eat(t_philo *ph)
{
	long	now;

	sem_wait(ph->seats);
	sem_wait(ph->forks);
	print_status(ph, "has taken a fork");
	sem_wait(ph->forks);
	print_status(ph, "has taken a fork");
	sem_post(ph->seats);
	sem_wait(ph->meal);
	now = get_time_us();
	if (now - ph->last_meal >= ph->time_to_die)
		announce_death(ph);
	else
		ph->last_meal = now;
	sem_post(ph->meal);
	ph->meals++;
	print_status(ph, "is eating");
	precise_sleep(ph->time_to_eat);
	sem_post(ph->forks);
	sem_post(ph->forks);
}
