/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: willda-s <willda-s@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/02 17:44:42 by willda-s          #+#    #+#             */
/*   Updated: 2025/08/06 17:10:50 by willda-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

int	check_death(t_philo *philo)
{
	pthread_mutex_lock(&philo->data->death_mutex);
	if (philo->data->philo_is_dead)
	{
		pthread_mutex_unlock(&philo->data->death_mutex);
		return (0);
	}
	pthread_mutex_unlock(&philo->data->death_mutex);
	return (1);
}

void	join_philo(t_data *data)
{
	size_t	i;
	void	*res;

	i = 0;
	while (i < data->nbr_philo)
	{
		pthread_join(data->philo[i].thread, &res);
		i++;
	}
	pthread_join(data->supervisor, NULL);
}

void	init_philo(t_data *data)
{
	size_t	i;

	i = 0;
	while (i < data->nbr_philo)
	{
		data->philo[i].id = i;
		data->philo[i].left_fork = &data->fork[i];
		data->philo[i].right_fork = &data->fork[(i + 1) % data->nbr_philo];
		data->philo[i].last_meal_time = get_time();
		data->philo[i].i_meal = 0;
		data->philo[i].philo_dead = false;
		data->philo[i].data = data;
		data->philo[i].l_fork = false;
		data->philo[i].r_fork = data->philo[(i + 1) % data->nbr_philo].l_fork;
		pthread_create(&data->philo[i].thread, NULL, routine, &data->philo[i]);
		i++;
	}
}

void	init_data(t_data *data, char **av)
{
	data->nbr_philo = ft_atoui(av[1], data);
	if (data->nbr_philo <= 0 || data->nbr_philo > 200)
	{
		printf("Error\nNumber of philosophers");
		free(data);
		exit(EXIT_FAILURE);
	}
	data->ttodie = ft_atoui(av[2], data);
	data->ttoeat = ft_atoui(av[3], data);
	data->ttosleep = ft_atoui(av[4], data);
	data->nbr_eat = -1;
	if (av[5])
		data->nbr_eat = ft_atoui(av[5], data);
	data->start = false;
	data->philo_is_dead = false;
	data->count = 0;
	pthread_mutex_init(&data->print_mutex, NULL);
	pthread_mutex_init(&data->start_mutex, NULL);
	pthread_mutex_init(&data->death_mutex, NULL);
	data->philo = malloc(sizeof(t_philo) * data->nbr_philo);
	if (!data->philo)
		free_all(data, 0);
	data->fork = malloc(sizeof(pthread_mutex_t) * data->nbr_philo);
	if (!data->fork)
		free_all(data, 0);
}
