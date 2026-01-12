/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-cad <jose-cad@student.42sp.org.b      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/10 13:39:01 by jose-cad          #+#    #+#             */
/*   Updated: 2026/01/10 13:39:03 by jose-cad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo_bonus.h"

void	init_state(t_state *state, t_params *params, int i)
{
	state->index = i;
	state->meals_eaten = 0;
	state->p = params;
	state->monitoring_active = false;
}

int	init_resources(t_state *state, t_params *params)
{
	clean_unlink();
	state->forks = sem_open("/forks", O_CREAT, 0644, params->num_philos);
	state->times_eaten_s = sem_open("/times_eaten_s", O_CREAT, 0644, 1);
	state->dead = sem_open("/dead", O_CREAT, 0644, 1);
	state->pr = sem_open("/pr", O_CREAT, 0644, 1);
	state->limit = sem_open("/limit", O_CREAT, 0644, params->num_philos - 1);
	state->finished = sem_open("/finished", O_CREAT, 0644, 0);
	state->die_time_s = sem_open("/die_time_s", O_CREAT, 0644, 1);
	if (state->forks == SEM_FAILED || state->times_eaten_s == SEM_FAILED
		|| state->dead == SEM_FAILED || state->pr == SEM_FAILED
		|| state->limit == SEM_FAILED || state->finished == SEM_FAILED
		|| state->die_time_s == SEM_FAILED)
		return (1);
	clean_unlink();
	return (0);
}

static char	*get_color(enum e_print print)
{
	if (print == e_dead)
		return (RED);
	if (print == e_thinking)
		return (GREEN);
	if (print == e_eating)
		return (YELLOW);
	if (print == e_sleeping)
		return (BLUE);
	if (print == e_fork)
		return (MAGENTA);
	return (RESET);
}

void	print_status(t_state *m, enum e_print print)
{
	const char	*msg[] = {
		"has taken a fork", "is eating", "is sleeping",
		"is thinking", "died"
	};
	char		*color;

	if (is_finished(m))
		return ;
	sem_wait(m->dead);
	if (print == e_dead)
		sem_post(m->finished);
	sem_post(m->dead);
	color = get_color(print);
	sem_wait(m->pr);
	printf("%s%lld %d %s%s\n", color, get_time_ms() - m->p->start_time,
		m->index + 1, msg[(int)print], RESET);
	sem_post(m->pr);
}

int	is_finished(t_state *m)
{
	int	value;

	sem_getvalue(m->finished, &value);
	return (value > 0);
}
