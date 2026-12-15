/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kizuna <kizuna@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/19 00:00:00 by student           #+#    #+#             */
/*   Updated: 2025/05/24 17:15:46 by kizuna           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	main(int argc, char **argv)
{
	t_program		program;
	t_philo			philos[200];
	pthread_mutex_t	forks[200];
	int				status;

	if (check_input(argc, argv) == 1)
		return (1);
	if (init_program(&program, philos, forks, argv))
	{
		printf("Error: Mutex initialization failed\n");
		return (1);
	}
	status = thread_create(&program);
	if (status == 2)
	{
		printf("Error: Thread join failed\n");
		return (1);
	}
	destroy_all(&program, forks, philos->num_of_philos);
	if (status)
		printf("Error: Thread creation failed\n");
	return (status);
}
