/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kizuna <kizuna@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/19 00:00:00 by student           #+#    #+#             */
/*   Updated: 2025/05/24 17:20:49 by kizuna           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <string.h>
# include <limits.h>
# include <pthread.h>
# include <sys/time.h>

typedef struct s_program
{
	int				stopped;
	size_t			start;
	pthread_mutex_t	lock;
	struct s_philo	*philos;
}					t_program;

typedef struct s_philo
{
	pthread_t		thread;
	int				id;
	int				meals_eaten;
	size_t			last_meal;
	size_t			time_to_die;
	size_t			time_to_eat;
	size_t			time_to_sleep;
	int				num_of_philos;
	int				num_times_to_eat;
	pthread_mutex_t	*r_fork;
	pthread_mutex_t	*l_fork;
	t_program		*program;
}					t_philo;

int		ft_atoi(const char *str);
int		ft_isdigit(int c);
size_t	get_current_time(void);
void	wait_ms(t_philo *philo, size_t milliseconds);
int		check_input(int argc, char **argv);
int		check_valid_args(char **argv);
int		init_program(t_program *program, t_philo *philos,
			pthread_mutex_t *forks, char **argv);
int		thread_create(t_program *program);
void	monitor(t_philo *philos);
void	eat(t_philo *philo);
void	philo_sleep(t_philo *philo);
int		stopped(t_philo *philo);
int		begin_meal(t_philo *philo);
void	print_message(char *str, t_philo *philo);
void	destroy_all(t_program *program, pthread_mutex_t *forks, int count);

#endif
