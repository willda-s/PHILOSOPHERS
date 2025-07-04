/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: williamguerreiro <williamguerreiro@stud    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/30 18:59:38 by willda-s          #+#    #+#             */
/*   Updated: 2025/07/04 15:24:27 by williamguer      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

void *check_philo_dead(void *arg)
{
    t_data *data = (t_data *)arg;
    int i;

    while (1)
    {
        i = 0;
        while (i < data->nbr_philo)
        {
            pthread_mutex_lock(&data->death_mutex);
            if ((get_time() - data->philo[i].last_meal_time) > data->ttodie)
            {
                pthread_mutex_lock(&data->print_mutex);
                printf("%zu %d died\n", get_time(), data->philo[i].id + 1);
                pthread_mutex_unlock(&data->print_mutex);
                data->philo_dead = true;
                pthread_mutex_unlock(&data->death_mutex);
                return NULL;
            }
            pthread_mutex_unlock(&data->death_mutex);
            i++;
        }
        usleep(1000);
    }
    return NULL;
}

void free_all(t_data *data)
{
	if (data->philo)
		free(data->philo);
	if (data->fork)
		free(data->fork);
	free(data);
	exit (EXIT_FAILURE);
}

int main(int ac, char **av)
{
	t_data *data;
	pthread_t supervisor;
	
	parsing(ac, av);
	data = malloc(sizeof(t_data));
	if (!data)
		return 1;
	init_data(data, av);
	pthread_create(&supervisor, NULL, check_philo_dead, data);


	
	print_fork_foreach_philo(data);
	join_philo(data);
	destroy_fork(data);
	pthread_mutex_destroy(&data->print_mutex);
	free_all(data);
}

//fonction pour tous les faire partir en meme temps
//routine
//

//number_of_philosophers time_to_die time_to_eat time_to_sleep