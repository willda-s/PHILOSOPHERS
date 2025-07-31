/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: willda-s <willda-s@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 16:41:21 by willda-s          #+#    #+#             */
/*   Updated: 2025/07/30 18:56:48 by willda-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

void print_fork_foreach_philo(t_data *data)
{
	size_t i = 0;
	while (i < data->nbr_philo)
	{
		printf("-------philo[%zu]------\n", i);
		printf("left fork[%lu]\n", i);
		printf("right fork[%lu]\n", (i + 1) % data->nbr_philo);
		i++;
	}
}
void print_data(t_data *data)
{
	printf("nbr philo = %zu\n", data->nbr_philo);
	printf("ttodie = %zu\n", data->ttodie);
	printf("ttoeat = %zu\n", data->ttoeat);
	printf("ttosleep = %zu\n", data->ttosleep);
}

int print_eating(t_philo *philo)
{
	if (!check_death(philo))
		return (0);
    pthread_mutex_lock(&philo->data->print_mutex);
    printf("%llu %d is eating\n", get_time() - philo->data->start_time, philo->id + 1);
    pthread_mutex_unlock(&philo->data->print_mutex);
	return (1);
}

int print_sleeping(t_philo *philo)
{
	if (!check_death(philo))
		return (0);
    pthread_mutex_lock(&philo->data->print_mutex);
    printf("%llu %d is sleeping\n", get_time() - philo->data->start_time, philo->id + 1);
    pthread_mutex_unlock(&philo->data->print_mutex);
	return (1);
}

int print_thinking(t_philo *philo)
{
	if (!check_death(philo))
		return (0);
    pthread_mutex_lock(&philo->data->print_mutex);
    printf("%llu %d is thinking\n", get_time() - philo->data->start_time, philo->id + 1);
    pthread_mutex_unlock(&philo->data->print_mutex);
	return (1);
}