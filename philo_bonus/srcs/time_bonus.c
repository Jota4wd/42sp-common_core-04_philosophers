/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-cad <jose-cad@student.42sp.org.b      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/10 13:38:53 by jose-cad          #+#    #+#             */
/*   Updated: 2026/01/10 13:38:55 by jose-cad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo_bonus.h"

t_msec	get_time_ms(void)
{
	struct timeval	t;

	if (gettimeofday(&t, NULL))
		return (-1);
	return (((long long)t.tv_sec * 1000) + ((long long)t.tv_usec / 1000));
}

void	wait_until(t_msec waiting_time)
{
	t_msec	t;
	t_msec	remaining;

	t = get_time_ms();
	while (1)
	{
		remaining = waiting_time - t;
		if (remaining <= 0)
			break ;
		if (remaining > 10)
			usleep(1000);
		else if (remaining > 1)
			usleep(100);
		else
			usleep(50);
		t = get_time_ms();
	}
}
