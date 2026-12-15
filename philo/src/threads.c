/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   threads.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kizuna <kizuna@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/19 00:00:00 by student           #+#    #+#             */
/*   Updated: 2025/05/24 17:24:33 by kizuna           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	think(t_philo *philo)
{
	print_message("is thinking", philo);
	if (philo->num_of_philos % 2 == 1
		&& philo->time_to_eat * 2 > philo->time_to_sleep)
		wait_ms(philo, philo->time_to_eat * 2 - philo->time_to_sleep);
}

static void	*philo_routine(void *pointer)
{
	t_philo	*philo;

	philo = (t_philo *)pointer;
	if (!stopped(philo) && philo->id % 2 == 0)
	{
		print_message("is thinking", philo);
		wait_ms(philo, philo->time_to_eat / 2);
	}
	while (!stopped(philo))
	{
		eat(philo);
		philo_sleep(philo);
		think(philo);
	}
	return (NULL);
}

static void	start_simulation(t_program *program, int count)
{
	int	i;

	program->start = get_current_time();
	program->stopped = (count != program->philos->num_of_philos);
	i = 0;
	while (i < count)
		program->philos[i++].last_meal = program->start;
	pthread_mutex_unlock(&program->lock);
	if (count == program->philos->num_of_philos)
		monitor(program->philos);
}

int	thread_create(t_program *program)
{
	t_philo	*philos;
	int		count;
	int		status;
	int		i;

	philos = program->philos;
	pthread_mutex_lock(&program->lock);
	count = 0;
	while (count < philos->num_of_philos)
	{
		if (pthread_create(&philos[count].thread, NULL,
				&philo_routine, &philos[count]) != 0)
			break ;
		count++;
	}
	start_simulation(program, count);
	i = 0;
	status = (count != philos->num_of_philos);
	while (i < count)
	{
		if (pthread_join(philos[i++].thread, NULL) != 0)
			status = 2;
	}
	return (status);
}
