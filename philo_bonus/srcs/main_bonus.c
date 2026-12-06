/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-cad <jose-cad@student.42sp.org.b      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/10 13:38:31 by jose-cad          #+#    #+#             */
/*   Updated: 2026/01/10 13:38:34 by jose-cad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo_bonus.h"

static void	init_philo(t_philo *ph)
{
	ph->pids = NULL;
	ph->forks = SEM_FAILED;
	ph->seats = SEM_FAILED;
	ph->print = SEM_FAILED;
	ph->full = SEM_FAILED;
	ph->stop = SEM_FAILED;
	ph->meal = SEM_FAILED;
	ph->id = 0;
	ph->meals = 0;
}

int	main(int argc, char **argv)
{
	t_philo	ph;
	int		status;

	init_philo(&ph);
	if (parse_args(argc, argv, &ph) != 0)
		return (1);
	if (ph.must_eat == 0)
		return (0);
	if (open_semaphores(&ph) != 0)
		return (error_msg("Semaphore creation failed"),
			close_semaphores(&ph), 1);
	ph.pids = malloc(sizeof(pid_t) * ph.nb_philos);
	if (!ph.pids)
		return (error_msg("Malloc failed"), close_semaphores(&ph), 1);
	memset(ph.pids, 0, sizeof(pid_t) * ph.nb_philos);
	status = run_simulation(&ph);
	free(ph.pids);
	close_semaphores(&ph);
	return (status);
}
