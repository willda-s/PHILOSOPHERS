/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ../includes/philo.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: willda-s <willda-s@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/30 18:27:42 by willda-s          #+#    #+#             */
/*   Updated: 2025/07/02 17:41:17 by willda-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
#define PHILO_H

#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/time.h>
#include <stdbool.h>

typedef struct s_data t_data;

typedef struct s_philo
{
	int 		id;
	size_t		last_meal_time;
	size_t		i_meal;
	pthread_mutex_t	*left_fork;
	pthread_mutex_t *right_fork;
	bool		philo_dead;
	bool			l_fork;
	bool			r_fork;
	pthread_t		thread;
	t_data			*data;
}	t_philo;

typedef struct s_data
{
	pthread_t supervisor;
	size_t		count;
	size_t		nbr_philo;
	size_t		ttodie;
	size_t		ttoeat;
	size_t		ttosleep;
	size_t		nbr_eat;
	size_t		start_time;
	t_philo		*philo;
	bool		start;
	bool 		philo_is_dead;
	pthread_mutex_t	*fork;
	pthread_mutex_t start_mutex;
	pthread_mutex_t print_mutex;
	pthread_mutex_t death_mutex;
}				t_data;	



int check_death(t_philo *philo);

//-------------FT_ATOUI.c----------
unsigned int	ft_atoui(const char *str);

//-------------PARSING.C-----------
void parsing(int ac, char **av);

//-------------INIT.C--------------
void init_data(t_data *data, char **av);

void init_philo(t_data *data);

void join_philo(t_data *data);

//-------------FT_TIME.C-----------
long long get_time(void);

void	ft_usleep(long long time_in_ms);

//-------------ROUTINE.C-----------
void *routine(void *arg);

//-------------FT_FORK.C-----------
void init_fork(t_data *data);

void destroy_fork(t_data *data);

int philo_take_forks(t_philo *philo);

void set_bool_false(t_philo *philo);

//-------------UTILS.C-------------
void print_fork_foreach_philo(t_data *data);

void print_data(t_data *data);

int print_eating(t_philo *philo);

int print_sleeping(t_philo *philo);

int print_thinking(t_philo *philo);

//-------------MAIN.C---------------
void free_all(t_data *data, bool destroy);

void *check_philo_dead(void *arg);

void philo_eat(t_philo *philo, pthread_mutex_t *first, pthread_mutex_t *second);

#endif