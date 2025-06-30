/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophers.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: willda-s <willda-s@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/30 18:27:42 by willda-s          #+#    #+#             */
/*   Updated: 2025/06/30 21:15:32 by willda-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

int	ft_atoi(const char *str);

void parsing(int ac, char **av);

typedef struct s_philo
{
	size_t		ttodie;
	size_t		ttoeat;
	size_t		ttosleep;
	int 		nbr_philo;
} 				t_philo;

typedef struct s_data
{

}				t_data;