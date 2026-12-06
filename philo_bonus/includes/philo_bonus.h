/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_bonus.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-cad <jose-cad@student.42sp.org.b      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/10 13:37:51 by jose-cad          #+#    #+#             */
/*   Updated: 2026/01/10 13:38:08 by jose-cad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_BONUS_H
# define PHILO_BONUS_H

# include <fcntl.h>
# include <limits.h>
# include <pthread.h>
# include <semaphore.h>
# include <signal.h>
# include <stdbool.h>
# include <stdlib.h>
# include <string.h>
# include <sys/time.h>
# include <sys/wait.h>
# include <unistd.h>

# define SEM_FORKS	"/philo_bonus_forks"
# define SEM_SEATS	"/philo_bonus_seats"
# define SEM_PRINT	"/philo_bonus_print"
# define SEM_FULL	"/philo_bonus_full"
# define SEM_STOP	"/philo_bonus_stop"
# define SEM_MEAL	"/philo_bonus_meal_"

typedef struct s_philo
{
	int			nb_philos;
	long		time_to_die;
	long		time_to_eat;
	long		time_to_sleep;
	long		think_time;
	int			must_eat;
	long		start_time;
	int			id;
	int			meals;
	long		last_meal;
	pid_t		*pids;
	sem_t		*forks;
	sem_t		*seats;
	sem_t		*print;
	sem_t		*full;
	sem_t		*stop;
	sem_t		*meal;
}	t_philo;

void	announce_death(t_philo *ph);
void	close_semaphores(t_philo *ph);
void	eat(t_philo *ph);
void	error_msg(char *msg);
long	get_time_us(void);
int		open_meal_semaphore(t_philo *ph);
int		open_semaphores(t_philo *ph);
int		parse_args(int argc, char **argv, t_philo *ph);
void	philo_process(t_philo *ph, int id);
void	precise_sleep(long us);
void	print_status(t_philo *ph, char *msg);
int		put_nbr(char *buf, long n);
int		run_simulation(t_philo *ph);
void	write_status(t_philo *ph, char *msg);

#endif
