/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: willda-s <willda-s@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/02 18:40:29 by willda-s          #+#    #+#             */
/*   Updated: 2025/07/29 22:40:12 by willda-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

static void synchronize_start(t_data *data)
{
	pthread_mutex_lock(&data->start_mutex);
	while (!data->start)
    {
        pthread_mutex_unlock(&data->start_mutex);
        ft_usleep(100);
        pthread_mutex_lock(&data->start_mutex);
    }
	pthread_mutex_unlock(&data->start_mutex);
}

static int philo_take_forks(t_philo *philo)
{
    if (philo->data->nbr_philo == 1)
    {
		ft_usleep(philo->data->ttodie);
        return (0);
    }
    if (philo->id % 2 == 0)
    {
        pthread_mutex_lock(philo->left_fork);
        pthread_mutex_lock(philo->right_fork);
    }
    else
    {
        pthread_mutex_lock(philo->right_fork);
        pthread_mutex_lock(philo->left_fork);
    }
    return (1);
}

static void philo_eat(t_philo *philo)
{
    ft_usleep(philo->data->ttoeat);
	pthread_mutex_lock(&philo->data->death_mutex);
    philo->last_meal_time = get_time();
	philo->i_meal++;
    pthread_mutex_unlock(&philo->data->death_mutex);
    pthread_mutex_unlock(philo->left_fork);
    pthread_mutex_unlock(philo->right_fork);
}

void	*routine(void *arg)
{
    t_philo	*philo;

    philo = (t_philo *)arg;
    synchronize_start(philo->data);
    pthread_mutex_lock(&philo->data->death_mutex);
    philo->last_meal_time = get_time();
    pthread_mutex_unlock(&philo->data->death_mutex);
    while (1)
    {
		if (!check_death(philo))
			break;
		if (!philo_take_forks(philo))
            break;
		if (!print_eating(philo))
			break;
    	philo_eat(philo);
        if (!print_sleeping(philo))
			break;
        ft_usleep(philo->data->ttosleep);
        if (!print_thinking(philo))
			break;
        if (philo->data->nbr_philo % 2 == 1)
			ft_usleep((philo->data->ttoeat * 2 - philo->data->ttosleep));
    }
    return (NULL);
}
