/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosopher.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qrajendr <qrajendr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/10 01:42:33 by qrajendr          #+#    #+#             */
/*   Updated: 2025/06/10 01:42:33 by qrajendr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	philo_sleep_and_think(t_philo *philo)
{
	print_status(philo, "is sleeping");
	precise_sleep(philo->data->args.time_to_sleep);
	print_status(philo, "is thinking");
}

static void	take_forks_and_eat(t_philo *philo, int left, int right)
{
	if (philo->id % 2 == 1)
	{
		pthread_mutex_lock(&philo->data->forks[left]);
		print_status(philo, "has taken a fork");
		pthread_mutex_lock(&philo->data->forks[right]);
		print_status(philo, "has taken a fork");
	}
	else
	{
		pthread_mutex_lock(&philo->data->forks[right]);
		print_status(philo, "has taken a fork");
		pthread_mutex_lock(&philo->data->forks[left]);
		print_status(philo, "has taken a fork");
	}
	print_status(philo, "is eating");
	pthread_mutex_lock(&philo->data->meal_mutex);
	philo->last_meal_time = get_time_ms();
	philo->meals_eaten++;
	pthread_mutex_unlock(&philo->data->meal_mutex);
	precise_sleep(philo->data->args.time_to_eat);
}

static void	philo_eat(t_philo *philo)
{
	int	left_fork;
	int	right_fork;

	left_fork = philo->id - 1;
	right_fork = philo->id % philo->data->args.num_philos;
	take_forks_and_eat(philo, left_fork, right_fork);
	pthread_mutex_unlock(&philo->data->forks[left_fork]);
	pthread_mutex_unlock(&philo->data->forks[right_fork]);
	precise_sleep(1);
}

void	*philosopher_routine(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	if (philo->data->args.num_philos == 1)
	{
		pthread_mutex_lock(&philo->data->forks[0]);
		print_status(philo, "has taken a fork");
		while (!is_simulation_end(philo->data))
			precise_sleep(1);
		pthread_mutex_unlock(&philo->data->forks[0]);
		return (NULL);
	}
	if (philo->id % 2 == 0)
		precise_sleep(15);
	precise_sleep(philo->data->start_time - get_time_ms());
	while (!is_simulation_end(philo->data))
	{
		philo_eat(philo);
		if (is_simulation_end(philo->data))
			break ;
		philo_sleep_and_think(philo);
	}
	return (NULL);
}
