/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   process_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-cad <jose-cad@student.42sp.org.b      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/10 13:39:27 by jose-cad          #+#    #+#             */
/*   Updated: 2026/01/10 13:39:29 by jose-cad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo_bonus.h"

/*
** Os filhos só são recolhidos (waitpid) depois de mortos, então nenhum PID
** é liberado antes do kill: não há risco de matar um processo alheio.
*/
static int	end_simulation(t_philo *ph, int count, int status)
{
	int	i;

	i = 0;
	while (i < count)
	{
		kill(ph->pids[i], SIGKILL);
		i++;
	}
	i = 0;
	while (i < count)
	{
		waitpid(ph->pids[i], NULL, 0);
		i++;
	}
	return (status);
}

static void	*full_watcher(void *arg)
{
	t_philo	*ph;
	int		i;

	ph = (t_philo *)arg;
	i = 0;
	while (i < ph->nb_philos)
	{
		sem_wait(ph->full);
		i++;
	}
	sem_post(ph->stop);
	return (NULL);
}

/*
** Todos começam no mesmo start_time, marcado um pouco no futuro, para que
** os primeiros forks não ganhem vantagem sobre os últimos. O pai espera um
** único sinal em stop: uma morte ou o aviso do full_watcher.
*/
int	run_simulation(t_philo *ph)
{
	pthread_t	watcher;
	int			i;

	ph->start_time = get_time_us() + 5000 + ph->nb_philos * 200L;
	i = 0;
	while (i < ph->nb_philos)
	{
		ph->pids[i] = fork();
		if (ph->pids[i] < 0)
			return (error_msg("Fork failed"), end_simulation(ph, i, 1));
		if (ph->pids[i] == 0)
			philo_process(ph, i + 1);
		i++;
	}
	if (pthread_create(&watcher, NULL, full_watcher, ph) != 0)
		return (error_msg("Thread creation failed"),
			end_simulation(ph, i, 1));
	sem_wait(ph->stop);
	end_simulation(ph, ph->nb_philos, 0);
	i = -1;
	while (++i < ph->nb_philos)
		sem_post(ph->full);
	pthread_join(watcher, NULL);
	return (0);
}
