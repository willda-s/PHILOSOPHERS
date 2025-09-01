/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_time.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: willda-s <willda-s@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/02 17:05:29 by willda-s          #+#    #+#             */
/*   Updated: 2025/09/01 23:56:03 by willda-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

long long	get_time(void)
{
	struct timeval	time;

	gettimeofday(&time, NULL);
	return ((time.tv_sec * 1000) + (time.tv_usec / 1000));
}

int	ft_usleep_check_sim(long long time_in_ms, t_data *data)
{
	long long	start;

	start = get_time();
	while (get_time() - start < time_in_ms)
	{
		pthread_mutex_lock(&data->death_mutex);
		if (data->philo_is_dead)
		{
			pthread_mutex_unlock(&data->death_mutex);
			return (0);
		}
		pthread_mutex_unlock(&data->death_mutex);
		usleep(100);
	}
	return (1);
}

void	ft_usleep(long long time_in_ms)
{
	long long	start;

	start = get_time();
	while (get_time() - start < time_in_ms)
		usleep(100);
}

void	synchronize_start(t_data *data)
{
	pthread_mutex_lock(&data->start_mutex);
	while (!data->start)
	{
		pthread_mutex_unlock(&data->start_mutex);
		usleep(100);
		pthread_mutex_lock(&data->start_mutex);
	}
	pthread_mutex_unlock(&data->start_mutex);
}
