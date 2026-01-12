/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-cad <jose-cad@student.42sp.org.b      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/10 13:36:40 by jose-cad          #+#    #+#             */
/*   Updated: 2026/01/10 13:36:43 by jose-cad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

long	get_time_us(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000000 + tv.tv_usec);
}

void	sleep_ms(long ms, t_data *data)
{
	long	start;
	long	elapsed;
	long	remaining;

	start = get_time_us();
	while (!is_stopped(data))
	{
		elapsed = get_time_us() - start;
		if (elapsed >= ms * 1000)
			break ;
		remaining = (ms * 1000) - elapsed;
		if (remaining > 10000)
			usleep(5000);
		else if (remaining > 1000)
			usleep(500);
		else
			usleep(100);
	}
}
