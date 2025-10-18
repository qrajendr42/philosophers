/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qrajendr <qrajendr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/08 02:02:01 by qrajendr          #+#    #+#             */
/*   Updated: 2025/06/25 12:30:07 by qrajendr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <pthread.h>
# include <sys/time.h>
# include <string.h>

typedef struct s_args
{
	int	num_philos;
	int	time_to_die;
	int	time_to_eat;
	int	time_to_sleep;
	int	must_eat_count;
	int	eat_limit_enabled;
}	t_args;

typedef struct s_philo
{
	int				id;
	int				meals_eaten;
	long			last_meal_time;
	pthread_t		thread;
	struct s_data	*data;
}	t_philo;

typedef struct s_data
{
	t_args			args;
	t_philo			*philos;
	pthread_mutex_t	*forks;
	pthread_mutex_t	print_mutex;
	pthread_mutex_t	death_mutex;
	pthread_mutex_t	meal_mutex;
	long			start_time;
	int				simulation_end;
}	t_data;

int		init_data(t_data *data, t_args *args);

int		start_simulation(t_data *data);

void	*philosopher_routine(void *arg);

long	get_time_ms(void);
void	precise_sleep(long duration);
void	print_status(t_philo *philo, char *status);

int		is_simulation_end(t_data *data);
void	set_simulation_end(t_data *data);
int		launch_philosophers(t_data *data);
int		join_philosophers(t_data *data);

#endif