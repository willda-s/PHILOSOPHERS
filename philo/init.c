/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: willda-s <willda-s@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/02 17:44:42 by willda-s          #+#    #+#             */
/*   Updated: 2025/07/02 19:08:22 by willda-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/philo.h"

void init_data(t_data *data, char **av)
{
	data->nbr_philo = ft_atoui(av[1]);
	data->ttodie = ft_atoui(av[2]);
	data->ttoeat = ft_atoui(av[3]);
	data->ttosleep = ft_atoui(av[4]);
	data->start = false;
	// data->fork = init_fork(data);
	init_philo(data);
	// data->start_mutex = 
}

void init_philo(t_data *data)
{
	int i;

	i = 0;
	while(i < data->nbr_philo)
	{
		data->philo[i].id = i;
		data->philo[i].left_fork = data->fork[i];
		data->philo[i].right_fork = data->fork[(i + 1) % 5];
		data->philo[i].last_meal_time = get_time();
	}
}