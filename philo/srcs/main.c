/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-cad <jose-cad@student.42sp.org.b      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/10 13:35:57 by jose-cad          #+#    #+#             */
/*   Updated: 2026/01/10 13:36:02 by jose-cad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	main(int argc, char **argv)
{
	t_table	table;
	int		status;

	if (argc != 5 && argc != 6)
	{
		error_exit("Usage: ./philo number_of_philosophers time_to_die "
			"time_to_eat time_to_sleep "
			"[number_of_times_each_philosopher_must_eat]");
		return (1);
	}
	if (parse_args(argc, argv, &table.data) != 0)
		return (1);
	if (table.data.must_eat_count == 0)
		return (0);
	if (init_table(&table) != 0)
		return (1);
	status = start_simulation(&table);
	cleanup(&table);
	return (status);
}
