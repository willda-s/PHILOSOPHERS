/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: willda-s <willda-s@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/30 18:59:38 by willda-s          #+#    #+#             */
/*   Updated: 2025/07/29 22:37:08 by willda-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

void *check_philo_dead(void *arg)
{
    t_data *data = (t_data *)arg;
    int i;
	int count;

    while (1)
    {
        i = 0;
		count = 0;
        while (i < data->nbr_philo)
        {
            pthread_mutex_lock(&data->death_mutex);
            if ((get_time() - data->philo[i].last_meal_time) > data->ttodie)
            {
                pthread_mutex_lock(&data->print_mutex);
                printf("%llu %d died\n", get_time() - data->start_time, data->philo[i].id + 1);
                pthread_mutex_unlock(&data->print_mutex);
                data->philo_is_dead = true;
                pthread_mutex_unlock(&data->death_mutex);
                return(NULL);
            }
			if (data->nbr_eat && data->philo[i].i_meal >= data->nbr_eat)
			{
				count++;
				if (count == data->nbr_philo)
				{
					data->philo_is_dead = true;
                	pthread_mutex_unlock(&data->death_mutex);
					return (NULL);
				}
			}
            pthread_mutex_unlock(&data->death_mutex);
            i++;
        }
        ft_usleep(100);
    }
    return (NULL);
} 

void free_all(t_data *data, bool destroy)
{
	if (destroy)
	{
		join_philo(data);
		pthread_join(data->supervisor, NULL);
		destroy_fork(data);
	}
	pthread_mutex_destroy(&data->print_mutex);
	pthread_mutex_destroy(&data->start_mutex);
	pthread_mutex_destroy(&data->death_mutex);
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
	
	parsing(ac, av);
	data = malloc(sizeof(t_data));
	if (!data)
		return (EXIT_FAILURE);
	init_data(data, av);
	init_fork(data);
    data->start_time = get_time();
	init_philo(data);
    pthread_mutex_lock(&data->start_mutex);
    data->start = true;
    pthread_mutex_unlock(&data->start_mutex);
	pthread_create(&data->supervisor, NULL, check_philo_dead, data);
	// print_fork_foreach_philo(data);
	free_all(data, 1);
}

//number_of_philosophers time_to_die time_to_eat time_to_sleep nbr_of_meal_for_each_philo

//booleen ou mutex check pour les fork ?

/*
Ceci s’appelle une situation de compétition ou un accès concurrent(" data race" en anglais).

Ce genre de situation survient quand le programme dépend de la progression ou du timing d’autres événements incontrôlables. 
Et il est impossible de prédire si le système d’exploitation choisira le bon ordonnancement pour nos threads.
*/

/*
Un deadlock se produit lorsque le processus en attente retient encore une autre ressource
dont le premier a besoin avant de pouvoir se terminer.
*/