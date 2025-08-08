/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_death.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: willda-s <willda-s@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/30 19:44:02 by willda-s          #+#    #+#             */
/*   Updated: 2025/08/08 16:03:20 by willda-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

static int	check_nbrofmeal(t_philo *philo)
{
	pthread_mutex_lock(&philo->data->death_mutex);
	if (philo->data->nbr_eat != -1
		&& philo->i_meal >= (size_t)philo->data->nbr_eat)
	{
		philo->data->count++;
		if (philo->data->count == philo->data->nbr_philo)
		{
			philo->data->philo_is_dead = true;
			pthread_mutex_unlock(&philo->data->death_mutex);
			return (0);
		}
	}
	pthread_mutex_unlock(&philo->data->death_mutex);
	return (1);
}

static int	check_lastmealtime(t_data *data, int i)
{
	pthread_mutex_lock(&data->death_mutex);
	if ((get_time() - data->philo[i].last_meal_time) > data->ttodie)
	{
		pthread_mutex_lock(&data->print_mutex);
		printf("%llu %d died\n", get_time() - data->start_time,
			data->philo[i].id + 1);
		pthread_mutex_unlock(&data->print_mutex);
		data->philo_is_dead = true;
		pthread_mutex_unlock(&data->death_mutex);
		return (0);
	}
	pthread_mutex_unlock(&data->death_mutex);
	return (1);
}

void	*check_philo_dead(void *arg)
{
	t_data	*data;
	size_t	i;

	data = (t_data *)arg;
	while (1)
	{
		i = 0;
		pthread_mutex_lock(&data->death_mutex);
		data->count = 0;
		pthread_mutex_unlock(&data->death_mutex);
		while (i < data->nbr_philo)
		{
			if (!check_lastmealtime(data, i))
				return (NULL);
			if (!check_nbrofmeal(&data->philo[i]))
				return (NULL);
			i++;
		}
		ft_usleep(100);
	}
	return (NULL);
}
