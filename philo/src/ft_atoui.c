/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoui.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: willda-s <willda-s@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/05 14:51:29 by willda-s          #+#    #+#             */
/*   Updated: 2025/08/03 07:31:48 by willda-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"
static void		check_overflow(const char *str, unsigned int nb, int i, t_data *data)
{
		if (nb > (UINT_MAX - (str[i] - '0')) / 10)
		{
			printf("Error\nOverflow in argument");
			free(data);
			exit (EXIT_FAILURE);
		}
		return;
}
unsigned int	ft_atoui(const char *str, t_data *data)
{
	int				i;
	unsigned int	res;
	unsigned int	nb;

	i = 0;
	nb = 0;
	res = 1;
	while ((str[i] >= 9 && str[i] <= 13) || str[i] == 32)
		i++;
	if (str[i] == '+' || str[i] == '-')
	{
		if (str[i] == '-')
			res *= (-1);
		i++;
	}
	while (str[i] >= '0' && str[i] <= '9')
	{
		check_overflow(str, nb, i, data);
		nb = nb * 10 + (str[i] - 48);
		i++;
	}
	return (nb * res);
}
