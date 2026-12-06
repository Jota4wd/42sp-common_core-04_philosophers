/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-cad <jose-cad@student.42sp.org.b      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/10 13:36:14 by jose-cad          #+#    #+#             */
/*   Updated: 2026/01/10 13:36:16 by jose-cad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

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
** quem acabou de comer volte à mesa antes do vizinho mais faminto.
*/
static void	set_think_time(t_data *data)
{
	data->think_time = 0;
	if (data->nb_philos % 2 == 1)
		data->think_time = data->time_to_eat * 2 - data->time_to_sleep;
	if (data->think_time < 0)
		data->think_time = 0;
}

int	parse_args(int ac, char **av, t_data *data)
{
	long	values[5];
	int		i;

	values[4] = -1;
	i = 1;
	while (i < ac)
	{
		if (parse_number(av[i], &values[i - 1]) != 0)
			return (error_exit("Invalid argument"), 1);
		i++;
	}
	if (values[0] < 1)
		return (error_exit("Invalid number of philosophers"), 1);
	data->nb_philos = values[0];
	data->time_to_die = values[1] * 1000;
	data->time_to_eat = values[2] * 1000;
	data->time_to_sleep = values[3] * 1000;
	data->must_eat_count = values[4];
	data->stop = false;
	set_think_time(data);
	return (0);
}
