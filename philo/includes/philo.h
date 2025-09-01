/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: willda-s <willda-s@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/03 06:23:06 by willda-s          #+#    #+#             */
/*   Updated: 2025/09/01 23:56:17 by willda-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <limits.h>
# include <pthread.h>
# include <stdbool.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>
# include <unistd.h>

typedef struct s_data	t_data;

typedef struct s_philo
{
	int					id;
	size_t				last_meal_time;
	size_t				i_meal;
	pthread_mutex_t		*left_fork;
	pthread_mutex_t		*right_fork;
	bool				l_fork;
	bool				r_fork;
	pthread_t			thread;
	t_data				*data;
}						t_philo;

typedef struct s_data
{
	pthread_t			supervisor;
	size_t				count;
	size_t				nbr_philo;
	size_t				ttodie;
	size_t				ttoeat;
	size_t				ttosleep;
	int					nbr_eat;
	size_t				start_time;
	t_philo				*philo;
	bool				start;
	bool				philo_is_dead;
	pthread_mutex_t		*fork;
	pthread_mutex_t		start_mutex;
	pthread_mutex_t		print_mutex;
	pthread_mutex_t		death_mutex;
}						t_data;

int						check_death(t_philo *philo);

unsigned int			ft_atoui(const char *str, t_data *data);

void					parsing(int ac, char **av);

void					init_data(t_data *data, char **av);

void					init_philo(t_data *data);

void					join_philo(t_data *data);

long long				get_time(void);

void					synchronize_start(t_data *data);

void					ft_usleep(long long time_in_ms);

int						ft_usleep_check_sim(long long time_in_ms, t_data *data);

void					*routine(void *arg);

void					init_fork(t_data *data);

void					destroy_fork(t_data *data);

int						philo_take_forks(t_philo *philo);

int						philo_eat(t_philo *philo, pthread_mutex_t *first,
							pthread_mutex_t *second);

int						print_eating(t_philo *philo);

int						print_sleeping(t_philo *philo);

int						print_thinking(t_philo *philo);

void					free_all(t_data *data, bool destroy);

void					*check_philo_dead(void *arg);

#endif