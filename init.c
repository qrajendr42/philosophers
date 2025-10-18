/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qrajendr <qrajendr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/08 03:51:00 by qrajendr          #+#    #+#             */
/*   Updated: 2025/06/19 06:31:43 by qrajendr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	init_philosophers(t_data *data)
{
	int	i;

	data->philos = malloc(sizeof(t_philo) * data->args.num_philos);
	if (!data->philos)
		return (1);
	i = 0;
	while (i < data->args.num_philos)
	{
		data->philos[i].id = i + 1;
		data->philos[i].meals_eaten = 0;
		data->philos[i].last_meal_time = data->start_time;
		data->philos[i].data = data;
		i++;
	}
	return (0);
}

static void	destroy_forks(t_data *data, int count)
{
	count--;
	while (count >= 0)
		pthread_mutex_destroy(&data->forks[count]);
}

static int	init_forks_mutexes(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->args.num_philos)
	{
		if (pthread_mutex_init(&data->forks[i], NULL) != 0)
		{
			destroy_forks(data, i);
			free(data->forks);
			pthread_mutex_destroy(&data->print_mutex);
			pthread_mutex_destroy(&data->death_mutex);
			return (1);
		}
		i++;
	}
	return (0);
}

static int	init_mutexes(t_data *data)
{
	if (pthread_mutex_init(&data->print_mutex, NULL) != 0)
		return (1);
	if (pthread_mutex_init(&data->death_mutex, NULL) != 0)
	{
		pthread_mutex_destroy(&data->print_mutex);
		return (1);
	}
	if (init_forks_mutexes(data) != 0)
		return (1);
	if (pthread_mutex_init(&data->meal_mutex, NULL) != 0)
		return (1);
	return (0);
}

int	init_data(t_data *data, t_args *args)
{
	data->args = *args;
	data->philos = NULL;
	data->forks = NULL;
	data->start_time = get_time_ms();
	data->simulation_end = 0;
	data->forks = malloc(sizeof(pthread_mutex_t) * args->num_philos);
	if (!data->forks)
		return (1);
	if (init_mutexes(data) != 0)
		return (1);
	if (init_philosophers(data) != 0)
		return (1);
	return (0);
}
