/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: willda-s <willda-s@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/02 18:40:29 by willda-s          #+#    #+#             */
/*   Updated: 2025/07/04 23:56:38 by willda-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

void synchronize_start(t_data *data)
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

void *routine(void *arg)
{
	t_philo *philo = (t_philo *)arg;
	pthread_t tid = pthread_self();
	
	synchronize_start(philo->data);
	pthread_mutex_lock(&philo->data->print_mutex);
	printf("Thread running %ld!\n", (unsigned long)tid);
	pthread_mutex_unlock(&philo->data->print_mutex);
    return (NULL);
}