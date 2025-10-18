/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulation.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qrajendr <qrajendr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/10 01:42:40 by qrajendr          #+#    #+#             */
/*   Updated: 2025/06/10 01:42:40 by qrajendr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	check_all_ate_enough(t_data *data)
{
	int	i;

	if (!data->args.eat_limit_enabled)
		return (0);
	i = 0;
	while (i < data->args.num_philos)
	{
		if (data->philos[i].meals_eaten < data->args.must_eat_count)
			return (0);
		i++;
	}
	return (1);
}

static int	check_philosopher_deaths(t_data *data)
{
	int		i;
	long	current_time;

	i = 0;
	while (i < data->args.num_philos && !is_simulation_end(data))
	{
		pthread_mutex_lock(&data->meal_mutex);
		current_time = get_time_ms();
		if (current_time - data->philos[i].last_meal_time
			>= data->args.time_to_die)
		{
			pthread_mutex_unlock(&data->meal_mutex);
			print_status(&data->philos[i], "died");
			set_simulation_end(data);
			return (1);
		}
		pthread_mutex_unlock(&data->meal_mutex);
		i++;
	}
	return (0);
}

static void	*monitor_death(void *arg)
{
	t_data	*data;

	data = (t_data *)arg;
	while (!is_simulation_end(data))
	{
		if (check_philosopher_deaths(data))
			return (NULL);
		if (check_all_ate_enough(data))
		{
			set_simulation_end(data);
			return (NULL);
		}
		precise_sleep(1);
	}
	return (NULL);
}

int	start_simulation(t_data *data)
{
	pthread_t	monitor_thread;
	int			i;

	data->start_time = get_time_ms();
	i = 0;
	while (i < data->args.num_philos)
	{
		data->philos[i].last_meal_time = data->start_time;
		i++;
	}
	if (launch_philosophers(data) != 0)
		return (1);
	if (pthread_create(&monitor_thread, NULL, monitor_death, data) != 0)
		return (1);
	if (join_philosophers(data) != 0)
		return (1);
	if (pthread_join(monitor_thread, NULL) != 0)
		return (1);
	pthread_mutex_destroy(&data->meal_mutex);
	return (0);
}
