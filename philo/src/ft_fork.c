/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_fork.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: willda-s <willda-s@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 16:35:33 by willda-s          #+#    #+#             */
/*   Updated: 2025/07/04 19:44:38 by willda-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

void init_fork(t_data *data)
{
	int i;

	i = 0;
	while(i < data->nbr_philo)
	{
		pthread_mutex_init(&data->fork[i], NULL);
		i++;
	}
}

void destroy_fork(t_data *data)
{
	int i;

	i = 0;
	while(i < data->nbr_philo)
	{
		pthread_mutex_destroy(&data->fork[i]);
		i++;
	}

}