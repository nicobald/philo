#include "philo.h"

static int	init_mutexes(t_rules *rules)
{
	if (pthread_mutex_init(&rules->stop_mutex, NULL) != 0)
		return (0);
	if (pthread_mutex_init(&rules->print_mutex, NULL) != 0)
	{
		pthread_mutex_destroy(&rules->stop_mutex);
		return (0);
	}
	return (1);
}

static int	init_forks(t_rules *rules)
{
	int	i;

	rules->forks = malloc(sizeof(pthread_mutex_t) * rules->philo_count);
	if (!rules->forks)
		return (0);
	i = 0;
	while (i < rules->philo_count)
	{
		if (pthread_mutex_init(&rules->forks[i], NULL) != 0)
		{
			while (i > 0)
			{
				i--;
				pthread_mutex_destroy(&rules->forks[i]);
			}
			free(rules->forks);
			rules->forks = NULL;
			return (0);
		}
		i++;
	}
	return (1);
}

static int	init_philosophers(t_rules *rules, t_philo *philos)
{
	int	i;

	i = 0;
	while (i < rules->philo_count)
	{
		philos[i].id = i + 1;
		philos[i].meals_eaten = 0;
		philos[i].last_meal = 0;
		philos[i].rules = rules;
		philos[i].left_fork = &rules->forks[i];
		philos[i].right_fork = &rules->forks[(i + 1) % rules->philo_count];
		if (pthread_mutex_init(&philos[i].meal_mutex, NULL) != 0)
		{
			while (i > 0)
			{
				i--;
				pthread_mutex_destroy(&philos[i].meal_mutex);
			}
			return (0);
		}
		i++;
	}
	return (1);
}

int	init_simulation(t_rules *rules, t_philo **philos)
{
	if (!init_mutexes(rules))
		return (0);
	if (!init_forks(rules))
	{
		pthread_mutex_destroy(&rules->print_mutex);
		pthread_mutex_destroy(&rules->stop_mutex);
		return (0);
	}
	*philos = malloc(sizeof(t_philo) * rules->philo_count);
	if (!*philos)
	{
		cleanup_simulation(rules, NULL);
		return (0);
	}
	if (!init_philosophers(rules, *philos))
	{
		free(*philos);
		*philos = NULL;
		cleanup_simulation(rules, NULL);
		return (0);
	}
	return (1);
}

void	cleanup_simulation(t_rules *rules, t_philo *philos)
{
	int	i;

	if (philos)
	{
		i = 0;
		while (i < rules->philo_count)
		{
			pthread_mutex_destroy(&philos[i].meal_mutex);
			i++;
		}
		free(philos);
	}
	if (rules->forks)
	{
		i = 0;
		while (i < rules->philo_count)
		{
			pthread_mutex_destroy(&rules->forks[i]);
			i++;
		}
		free(rules->forks);
	}
	pthread_mutex_destroy(&rules->print_mutex);
	pthread_mutex_destroy(&rules->stop_mutex);
}
