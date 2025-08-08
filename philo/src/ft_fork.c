/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_fork.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: willda-s <willda-s@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 16:35:33 by willda-s          #+#    #+#             */
/*   Updated: 2025/08/08 18:13:43 by willda-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

void	init_fork(t_data *data)
{
	size_t	i;

	i = 0;
	while (i < data->nbr_philo)
	{
		if (pthread_mutex_init(&data->fork[i], NULL) == -1)
		{
			destroy_fork(data);
			free_all(data, 0);
		}
		i++;
	}
}

void	destroy_fork(t_data *data)
{
	size_t	i;

	i = 0;
	while (i < data->nbr_philo && &data->fork && &data->fork[i])
	{
		pthread_mutex_destroy(&data->fork[i]);
		i++;
	}
}

static void	take_left_fork(t_philo *philo)
{
	while (1)
	{
		pthread_mutex_lock(philo->left_fork);
		if (!philo->l_fork)
		{
			philo->l_fork = true;
			pthread_mutex_unlock(philo->left_fork);
			break ;
		}
		pthread_mutex_unlock(philo->left_fork);
	}
}

static void	take_right_fork(t_philo *philo)
{
	while (1)
	{
		pthread_mutex_lock(philo->right_fork);
		if (!philo->r_fork)
		{
			philo->r_fork = true;
			pthread_mutex_unlock(philo->right_fork);
			break ;
		}
		pthread_mutex_unlock(philo->right_fork);
	}
}

int	philo_take_forks(t_philo *philo)
{
	if (philo->data->nbr_philo == 1)
	{
		ft_usleep(philo->data->ttodie);
		return (0);
	}
	if (philo->id % 2 == 0)
	{
		take_left_fork(philo);
		take_right_fork(philo);
		philo_eat(philo, philo->left_fork, philo->right_fork);
	}
	else
	{
		take_right_fork(philo);
		take_left_fork(philo);
		philo_eat(philo, philo->right_fork, philo->left_fork);
	}
	return (1);
}
