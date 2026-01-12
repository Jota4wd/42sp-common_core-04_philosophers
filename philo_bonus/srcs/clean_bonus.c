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

void	clean_close(t_state *states, pid_t *pids)
{
	sem_close(states->dead);
	sem_close(states->pr);
	sem_close(states->forks);
	sem_close(states->finished);
	sem_close(states->times_eaten_s);
	sem_close(states->limit);
	sem_close(states->die_time_s);
	free(pids);
}

void	clean_unlink(void)
{
	sem_unlink("/forks");
	sem_unlink("/pr");
	sem_unlink("/dead");
	sem_unlink("/finished");
	sem_unlink("/limit");
	sem_unlink("/times_eaten_s");
	sem_unlink("/die_time_s");
}
