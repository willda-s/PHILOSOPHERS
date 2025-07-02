/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: willda-s <willda-s@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/30 18:27:42 by willda-s          #+#    #+#             */
/*   Updated: 2025/07/02 17:41:17 by willda-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/time.h>
#include <stdbool.h>

int	ft_atoi(const char *str);

void parsing(int ac, char **av);

size_t get_time(void);

typedef struct s_philo
{
	int 		id;
	size_t		ttodie;
	size_t		ttoeat;
	size_t		ttosleep;
	size_t		last_meal_time;
	bool		philo_dead;
	pthread_mutex_t	left_fork;
	pthread_mutex_t right_fork;
	pthread_t		thread;
	
}	t_philo;

typedef struct s_data
{
	int		nbr_philo;
	size_t		ttodie;
	size_t		ttoeat;
	size_t		ttosleep;
	t_philo		*philo;
	bool		start;
	pthread_mutex_t	*fork;
	pthread_mutex_t start_mutex;
}				t_data;