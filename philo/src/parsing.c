/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: willda-s <willda-s@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/30 18:22:31 by willda-s          #+#    #+#             */
/*   Updated: 2025/07/26 16:24:12 by willda-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

static int	ft_isdigit(int c)
{
	if (c >= '0' && c <= '9')
		return (1);
	else
		return (0);
}

static bool only_digit(char *av)
{
	int i;

	i = 0;
	while(av[i])
	{
		if (!ft_isdigit(av[i]))
			return (false);
		i++;
	}
	return (true);
}
void parsing(int ac, char **av)
{
	int	i;
	
	i = 1;
	if (ac >= 5 && ac <= 6)
	{
		while (av[i])
		{
			if (!only_digit(av[i]))
			{
				printf("Syntax error\n");
				exit(EXIT_FAILURE);
			}
			i++;
		}
		return ;
	}
	printf("Arguments error\n");
	exit (EXIT_FAILURE);
}


//la limite de philo est de 200, time_to_die time_to_sleep, time_to_eat ne doivent pas faire - de 60ms
//ses valeurs sont limites par le sujet de correction, dois-je quand meme les securiser dans mon code ???? 
