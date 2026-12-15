/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kizuna <kizuna@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/19 00:00:00 by student           #+#    #+#             */
/*   Updated: 2025/05/24 17:20:15 by kizuna           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	print_message(char *str, t_philo *philo)
{
	t_program	*program;

	program = philo->program;
	pthread_mutex_lock(&program->lock);
	if (!program->stopped)
		printf("%zu %d %s\n", get_current_time() - program->start,
			philo->id, str);
	pthread_mutex_unlock(&program->lock);
}

int	stopped(t_philo *philo)
{
	int	done;

	pthread_mutex_lock(&philo->program->lock);
	done = philo->program->stopped;
	pthread_mutex_unlock(&philo->program->lock);
	return (done);
}

void	destroy_all(t_program *program, pthread_mutex_t *forks, int count)
{
	while (count > 0)
		pthread_mutex_destroy(&forks[--count]);
	pthread_mutex_destroy(&program->lock);
}
