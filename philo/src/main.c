/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: willda-s <willda-s@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/30 18:59:38 by willda-s          #+#    #+#             */
/*   Updated: 2025/07/30 19:44:35 by willda-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

void free_all(t_data *data, bool destroy)
{
	if (destroy)
	{
		pthread_join(data->supervisor, NULL);
		join_philo(data);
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