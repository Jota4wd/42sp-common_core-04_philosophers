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

long	get_time_us(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000000L + tv.tv_usec);
}

/*
** Dorme em blocos cada vez menores até o alvo: pouca CPU e precisão de
** décimos de ms.
*/
void	precise_sleep(long us)
{
	long	end;
	long	remaining;

	end = get_time_us() + us;
	remaining = us;
	while (remaining > 0)
	{
		if (remaining > 1000000)
			usleep(500000);
		else if (remaining > 1000)
			usleep(remaining / 2);
		else
			usleep(100);
		remaining = end - get_time_us();
	}
}
