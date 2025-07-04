/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: williamguerreiro <williamguerreiro@stud    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/02 18:40:29 by willda-s          #+#    #+#             */
/*   Updated: 2025/07/04 15:20:21 by williamguer      ###   ########.fr       */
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
	t_data *data = arg;
	pthread_t tid = pthread_self();
	
	pthread_mutex_lock(&data->print_mutex);
   	printf("Thread running %ld!\n", (unsigned long)tid);
	pthread_mutex_unlock(&data->print_mutex);
    return NULL;
}