/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: willda-s <willda-s@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/02 18:40:29 by willda-s          #+#    #+#             */
/*   Updated: 2025/08/26 18:25:09 by willda-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

static void	synchronize_start(t_data *data)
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

void	philo_eat(t_philo *philo, pthread_mutex_t *first,
		pthread_mutex_t *second)
{
	pthread_mutex_lock(first);
	pthread_mutex_lock(second);
	if (philo->l_fork && philo->r_fork)
	{
		if (!print_eating(philo))
		{
			pthread_mutex_unlock(first);
			pthread_mutex_unlock(second);
			return ;
		}
		ft_usleep(philo->data->ttoeat);
		pthread_mutex_lock(&philo->data->death_mutex);
		philo->last_meal_time = get_time();
		philo->i_meal++;
		pthread_mutex_unlock(&philo->data->death_mutex);
		philo->l_fork = false;
		philo->r_fork = false;
	}
	pthread_mutex_unlock(first);
	pthread_mutex_unlock(second);
}

void	*routine(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	synchronize_start(philo->data);
	print_thinking(philo);
	if (philo->id % 2 == 1)
		ft_usleep(philo->data->ttoeat - 10);
	pthread_mutex_lock(&philo->data->death_mutex);
	philo->last_meal_time = get_time();
	pthread_mutex_unlock(&philo->data->death_mutex);
	while (1)
	{
		if (!check_death(philo))
			break ;
		if (!philo_take_forks(philo))
			break ;
		if (!print_sleeping(philo))
			break ;
		ft_usleep(philo->data->ttosleep);
		if (!print_thinking(philo))
			break ;
		if (philo->data->nbr_philo % 2 == 1)
			ft_usleep((philo->data->ttoeat * 2 - philo->data->ttosleep));
	}
	return (NULL);
}
