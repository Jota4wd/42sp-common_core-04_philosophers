/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-cad <jose-cad@student.42sp.org.b      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/10 13:38:44 by jose-cad          #+#    #+#             */
/*   Updated: 2026/01/10 13:38:48 by jose-cad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo_bonus.h"

static int	parse_number(char *str, long *out)
{
	long	n;
	int		i;

	i = 0;
	if (str[i] == '+')
		i++;
	if (!str[i])
		return (1);
	n = 0;
	while (str[i] >= '0' && str[i] <= '9')
	{
		n = n * 10 + (str[i] - '0');
		if (n > INT_MAX)
			return (1);
		i++;
	}
	if (str[i])
		return (1);
	*out = n;
	return (0);
}

/*
** Com número ímpar de filósofos, pensar por (2 * eat - sleep) impede que
** quem acabou de comer volte à mesa antes do mais faminto.
*/
static void	set_think_time(t_philo *ph)
{
	ph->think_time = 0;
	if (ph->nb_philos % 2 == 1)
		ph->think_time = ph->time_to_eat * 2 - ph->time_to_sleep;
	if (ph->think_time < 0)
		ph->think_time = 0;
}

int	parse_args(int argc, char **argv, t_philo *ph)
{
	long	values[5];
	int		i;

	if (argc != 5 && argc != 6)
		return (error_msg("Usage: ./philo_bonus number_of_philosophers "
				"time_to_die time_to_eat time_to_sleep "
				"[number_of_times_each_philosopher_must_eat]"), 1);
	values[4] = -1;
	i = 1;
	while (i < argc)
	{
		if (parse_number(argv[i], &values[i - 1]) != 0)
			return (error_msg("Invalid argument"), 1);
		i++;
	}
	if (values[0] < 1)
		return (error_msg("Invalid number of philosophers"), 1);
	ph->nb_philos = values[0];
	ph->time_to_die = values[1] * 1000;
	ph->time_to_eat = values[2] * 1000;
	ph->time_to_sleep = values[3] * 1000;
	ph->must_eat = values[4];
	set_think_time(ph);
	return (0);
}
