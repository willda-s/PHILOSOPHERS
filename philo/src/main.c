/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: willda-s <willda-s@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/30 18:59:38 by willda-s          #+#    #+#             */
/*   Updated: 2025/07/03 19:08:55 by willda-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

void free_all(t_data *data)
{
	if (data->philo)
		free(data->philo);
	if (data->fork)
		free(data->fork);
	free(data);
	exit (EXIT_FAILURE);
}

int main(int ac, char **av)
{
	t_data *data;
	
	parsing(ac, av);
	data = malloc(sizeof(t_data));
	if (!data)
		return 1;
	init_data(data, av);
	print_fork_foreach_philo(data);
	join_philo(data);
	destroy_fork(data);
	pthread_mutex_destroy(&data->print_mutex);
	free_all(data);
}

//fonction pour tous les faire partir en meme temps
//routine
//

//number_of_philosophers time_to_die time_to_eat time_to_sleep