/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: willda-s <willda-s@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/30 18:59:38 by willda-s          #+#    #+#             */
/*   Updated: 2025/08/03 06:23:40 by willda-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

void	free_all(t_data *data, bool destroy)
{
	if (destroy)
	{
		join_philo(data);
		destroy_fork(data);
	}
	pthread_mutex_destroy(&data->print_mutex);
	pthread_mutex_destroy(&data->start_mutex);
	pthread_mutex_destroy(&data->death_mutex);
	if (data->philo)
		free(data->philo);
	if (data->fork)
		free(data->fork);
	free(data);
	exit(EXIT_FAILURE);
}

int	main(int ac, char **av)
{
	t_data	*data;

	parsing(ac, av);
	data = malloc(sizeof(t_data));
	if (!data)
		return (EXIT_FAILURE);
	init_data(data, av);
	init_fork(data);
	data->start_time = get_time();
	init_philo(data);
	pthread_mutex_lock(&data->start_mutex);
	data->start = true;
	pthread_mutex_unlock(&data->start_mutex);
	pthread_create(&data->supervisor, NULL, check_philo_dead, data);
	free_all(data, 1);
}

// number_of_philosophers time_to_die time_to_eat time_to_sleep nbr_of_meal_for_each_philo

/*
	TO DO :
			ft_atoui avec secure overflow et underflow
			secure les inits ?
*/