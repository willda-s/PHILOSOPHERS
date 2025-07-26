/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: willda-s <willda-s@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/02 18:40:29 by willda-s          #+#    #+#             */
/*   Updated: 2025/07/26 17:46:42 by willda-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

static void synchronize_start(t_data *data)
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

static int philo_take_forks(t_philo *philo)
{
    if (philo->data->nbr_philo == 1)
    {
        usleep(philo->data->ttodie * 1000);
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

static void	philo_eat(t_philo *philo)
{
    print_eating(philo);
    pthread_mutex_lock(&philo->data->death_mutex);
    philo->last_meal_time = get_time();
	philo->i_meal++;
    pthread_mutex_unlock(&philo->data->death_mutex);
    usleep(philo->data->ttoeat * 1000);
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
        pthread_mutex_lock(&philo->data->death_mutex);
        if (philo->data->philo_is_dead)
        {
            pthread_mutex_unlock(&philo->data->death_mutex);
            break;
        }
        pthread_mutex_unlock(&philo->data->death_mutex);
        if (!philo_take_forks(philo))
            break;
        philo_eat(philo);
        print_sleeping(philo);
		if (philo->i_meal == philo->data->nbr_eat)
			break;
        usleep(philo->data->ttosleep * 1000);
        print_thinking(philo);
        if (philo->data->nbr_philo % 2 == 1)
			usleep((philo->data->ttoeat * 2 - philo->data->ttosleep) * 1000);
    }
    return (NULL);
}
