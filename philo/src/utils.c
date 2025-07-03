/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: willda-s <willda-s@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 16:41:21 by willda-s          #+#    #+#             */
/*   Updated: 2025/07/03 16:49:11 by willda-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

void print_fork_foreach_philo(t_data *data)
{
	int i = 0;
	while (i < data->nbr_philo)
	{
		printf("-------philo[%d]------\n", i);
		printf("left fork[%d]\n", i);
		printf("right fork[%d]\n", (i + 1) % data->nbr_philo);
		i++;
	}
}
void print_data(t_data *data)
{
	printf("nbr philo = %d\n", data->nbr_philo);
	printf("ttodie = %zu\n", data->ttodie);
	printf("ttoeat = %zu\n", data->ttoeat);
	printf("ttosleep = %zu\n", data->ttosleep);
}