/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: willda-s <willda-s@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/02 18:40:29 by willda-s          #+#    #+#             */
/*   Updated: 2025/09/01 23:56:09 by willda-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

static void	unlock_mutex_forks(pthread_mutex_t *first, pthread_mutex_t *second)
{
	pthread_mutex_unlock(first);
	pthread_mutex_unlock(second);
}

int	philo_eat(t_philo *philo, pthread_mutex_t *first, pthread_mutex_t *second)
{
	pthread_mutex_lock(first);
	pthread_mutex_lock(second);
	if (philo->l_fork && philo->r_fork)
	{
		if (!print_eating(philo))
		{
			unlock_mutex_forks(first, second);
			return (0);
		}
		if (!ft_usleep_check_sim(philo->data->ttoeat, philo->data))
		{
			unlock_mutex_forks(first, second);
			return (0);
		}
		pthread_mutex_lock(&philo->data->death_mutex);
		philo->last_meal_time = get_time();
		philo->i_meal++;
		pthread_mutex_unlock(&philo->data->death_mutex);
		philo->l_fork = false;
		philo->r_fork = false;
	}
	unlock_mutex_forks(first, second);
	return (1);
}

int	beginning_of_routine(t_philo *philo)
{
	synchronize_start(philo->data);
	print_thinking(philo);
	if (philo->id % 2 == 1)
	{
		if (!ft_usleep_check_sim(philo->data->ttoeat - 10, philo->data))
			return (0);
	}
	pthread_mutex_lock(&philo->data->death_mutex);
	philo->last_meal_time = get_time();
	pthread_mutex_unlock(&philo->data->death_mutex);
	return (1);
}

void	*routine(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	if (!beginning_of_routine(philo))
		return (NULL);
	while (1)
	{
		if (!check_death(philo))
			break ;
		if (!philo_take_forks(philo))
			break ;
		if (!print_sleeping(philo))
			break ;
		if (!ft_usleep_check_sim(philo->data->ttosleep, philo->data))
			break ;
		if (!print_thinking(philo))
			break ;
		if (philo->data->nbr_philo % 2 == 1)
		{
			if (!ft_usleep_check_sim(philo->data->ttoeat * 2
					- philo->data->ttosleep, philo->data))
				break ;
		}
	}
	return (NULL);
}
