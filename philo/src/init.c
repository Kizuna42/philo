/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kizuna <kizuna@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/19 00:00:00 by student           #+#    #+#             */
/*   Updated: 2025/05/24 17:16:07 by kizuna           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	assign_forks(t_philo *philo, pthread_mutex_t *forks, int i)
{
	int	philo_num;

	philo_num = philo->num_of_philos;
	philo->l_fork = &forks[i];
	if (i == 0)
		philo->r_fork = &forks[philo_num - 1];
	else
		philo->r_fork = &forks[i - 1];
}

static void	init_philos(t_philo *philos, t_program *program,
			pthread_mutex_t *forks, char **argv)
{
	int	i;

	i = 0;
	while (i < ft_atoi(argv[1]))
	{
		philos[i].id = i + 1;
		philos[i].program = program;
		philos[i].meals_eaten = 0;
		philos[i].time_to_die = ft_atoi(argv[2]);
		philos[i].time_to_eat = ft_atoi(argv[3]);
		philos[i].time_to_sleep = ft_atoi(argv[4]);
		philos[i].num_of_philos = ft_atoi(argv[1]);
		if (argv[5])
			philos[i].num_times_to_eat = ft_atoi(argv[5]);
		else
			philos[i].num_times_to_eat = -1;
		assign_forks(&philos[i], forks, i);
		i++;
	}
}

int	init_program(t_program *program, t_philo *philos,
		pthread_mutex_t *forks, char **argv)
{
	int	i;

	program->stopped = 0;
	program->philos = philos;
	if (pthread_mutex_init(&program->lock, NULL) != 0)
		return (1);
	i = 0;
	while (i < ft_atoi(argv[1]))
	{
		if (pthread_mutex_init(&forks[i], NULL) != 0)
		{
			destroy_all(program, forks, i);
			return (1);
		}
		i++;
	}
	init_philos(philos, program, forks, argv);
	return (0);
}
