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

int	put_nbr(char *buf, long n)
{
	char	tmp[20];
	int		len;
	int		i;

	len = 0;
	while (len == 0 || n > 0)
	{
		tmp[len++] = '0' + n % 10;
		n /= 10;
	}
	i = 0;
	while (i < len)
	{
		buf[i] = tmp[len - 1 - i];
		i++;
	}
	return (len);
}

/*
** Monta a linha inteira e envia num único write: sem buffer do stdio,
** nada se perde quando o processo é morto e nada se mistura num pipe.
*/
void	write_status(t_philo *ph, char *msg)
{
	char	buf[64];
	int		len;

	len = put_nbr(buf, (get_time_us() - ph->start_time) / 1000);
	buf[len++] = ' ';
	len += put_nbr(buf + len, ph->id);
	buf[len++] = ' ';
	while (*msg)
		buf[len++] = *msg++;
	buf[len++] = '\n';
	write(STDOUT_FILENO, buf, len);
}

void	print_status(t_philo *ph, char *msg)
{
	sem_wait(ph->print);
	write_status(ph, msg);
	sem_post(ph->print);
}

void	error_msg(char *msg)
{
	int	len;

	len = 0;
	while (msg[len])
		len++;
	write(STDERR_FILENO, "Error: ", 7);
	write(STDERR_FILENO, msg, len);
	write(STDERR_FILENO, "\n", 1);
}
