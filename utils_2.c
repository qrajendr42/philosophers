/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_2.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qrajendr <qrajendr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/17 01:21:48 by qrajendr          #+#    #+#             */
/*   Updated: 2025/06/24 22:41:37 by qrajendr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	launch_philosophers(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->args.num_philos)
	{
		if (pthread_create(&data->philos[i].thread, NULL,
				philosopher_routine, &data->philos[i]) != 0)
			return (1);
		precise_sleep(1);
		i++;
	}
	return (0);
}

int	is_simulation_end(t_data *data)
{
	int	result;

	pthread_mutex_lock(&data->death_mutex);
	result = data->simulation_end;
	pthread_mutex_unlock(&data->death_mutex);
	return (result);
}

void	set_simulation_end(t_data *data)
{
	pthread_mutex_lock(&data->death_mutex);
	data->simulation_end = 1;
	pthread_mutex_unlock(&data->death_mutex);
}

int	join_philosophers(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->args.num_philos)
	{
		if (pthread_join(data->philos[i].thread, NULL) != 0)
			return (1);
		i++;
	}
	return (0);
}
