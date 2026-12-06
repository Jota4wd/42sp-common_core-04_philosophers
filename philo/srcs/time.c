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
	return (tv.tv_sec * 1000000L + tv.tv_usec);
}

/*
** Dorme em blocos cada vez menores até o alvo: pouca CPU, precisão de
** décimos de ms e saída rápida quando a simulação para.
*/
void	sleep_us(long us, t_data *data)
{
	long	end;
	long	remaining;

	end = get_time_us() + us;
	remaining = us;
	while (remaining > 0 && !is_stopped(data))
	{
		if (remaining > 20000)
			usleep(10000);
		else if (remaining > 1000)
			usleep(remaining / 2);
		else
			usleep(100);
		remaining = end - get_time_us();
	}
}
