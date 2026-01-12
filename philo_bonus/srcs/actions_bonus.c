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

void	sleep_action(t_state *m)
{
	print_status(m, e_sleeping);
	wait_until(get_time_ms() + m->p->time_to_sleep);
}

void	think(t_state *m)
{
	print_status(m, e_thinking);
}

void	die(t_state *m)
{
	sem_wait(m->pr);
	printf(RED "%lld %d died\n" RESET,
		get_time_ms() - m->p->start_time, m->index + 1);
	exit(1);
}
