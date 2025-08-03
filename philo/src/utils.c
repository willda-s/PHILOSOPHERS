/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: willda-s <willda-s@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 16:41:21 by willda-s          #+#    #+#             */
/*   Updated: 2025/08/03 06:18:59 by willda-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

void	print_data(t_data *data)
{
	printf("nbr philo = %zu\n", data->nbr_philo);
	printf("ttodie = %zu\n", data->ttodie);
	printf("ttoeat = %zu\n", data->ttoeat);
	printf("ttosleep = %zu\n", data->ttosleep);
}

int	print_eating(t_philo *philo)
{
	if (!check_death(philo))
		return (0);
	pthread_mutex_lock(&philo->data->print_mutex);
	printf("%llu %d is eating\n", get_time() - philo->data->start_time,
		philo->id + 1);
	pthread_mutex_unlock(&philo->data->print_mutex);
	return (1);
}

int	print_sleeping(t_philo *philo)
{
	if (!check_death(philo))
		return (0);
	pthread_mutex_lock(&philo->data->print_mutex);
	printf("%llu %d is sleeping\n", get_time() - philo->data->start_time,
		philo->id + 1);
	pthread_mutex_unlock(&philo->data->print_mutex);
	return (1);
}

int	print_thinking(t_philo *philo)
{
	if (!check_death(philo))
		return (0);
	pthread_mutex_lock(&philo->data->print_mutex);
	printf("%llu %d is thinking\n", get_time() - philo->data->start_time,
		philo->id + 1);
	pthread_mutex_unlock(&philo->data->print_mutex);
	return (1);
}
