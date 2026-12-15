/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kizuna <kizuna@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/19 00:00:00 by student           #+#    #+#             */
/*   Updated: 2025/05/24 17:20:41 by kizuna           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	expired(t_philo *philo, size_t now)
{
	if (now - philo->last_meal < philo->time_to_die)
		return (0);
	philo->program->stopped = 1;
	printf("%zu %d died\n", now - philo->program->start, philo->id);
	return (1);
}

int	begin_meal(t_philo *philo)
{
	t_program	*program;
	size_t		now;
	int			started;

	program = philo->program;
	pthread_mutex_lock(&program->lock);
	now = get_current_time();
	started = (!program->stopped && !expired(philo, now));
	if (started)
	{
		philo->last_meal = now;
		printf("%zu %d is eating\n", now - program->start, philo->id);
	}
	pthread_mutex_unlock(&program->lock);
	return (started);
}

static int	finished(t_philo *philos)
{
	int		i;
	int		all_fed;
	size_t	now;

	if (philos->program->stopped)
		return (1);
	now = get_current_time();
	all_fed = (philos->num_times_to_eat != -1);
	i = 0;
	while (i < philos->num_of_philos)
	{
		if (expired(&philos[i], now))
			return (1);
		if (philos[i].meals_eaten < philos[i].num_times_to_eat)
			all_fed = 0;
		i++;
	}
	return (all_fed);
}

void	monitor(t_philo *philos)
{
	t_program	*program;

	program = philos->program;
	pthread_mutex_lock(&program->lock);
	while (!finished(philos))
	{
		pthread_mutex_unlock(&program->lock);
		usleep(500);
		pthread_mutex_lock(&program->lock);
	}
	program->stopped = 1;
	pthread_mutex_unlock(&program->lock);
}
