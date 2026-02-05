#include "philo.h"

typedef struct s_monitor_args
{
	t_rules	*rules;
	t_philo	*philos;
}	t_monitor_args;

static void	handle_single_philo(t_philo *philo)
{
	pthread_mutex_lock(philo->left_fork);
	log_action(philo, "has taken a fork");
	msleep_precise(philo->rules->time_to_die + 1, philo->rules);
	pthread_mutex_unlock(philo->left_fork);
}

static void	lock_forks(t_philo *philo)
{
	pthread_mutex_t	*first;
	pthread_mutex_t	*second;

	if (philo->id % 2 == 0)
	{
		first = philo->right_fork;
		second = philo->left_fork;
	}
	else
	{
		first = philo->left_fork;
		second = philo->right_fork;
	}
	pthread_mutex_lock(first);
	log_action(philo, "has taken a fork");
	if (first == second)
		return ;
	pthread_mutex_lock(second);
	log_action(philo, "has taken a fork");
}

static void	eat(t_philo *philo)
{
	pthread_mutex_lock(&philo->meal_mutex);
	philo->last_meal = now_ms();
	philo->meals_eaten += 1;
	pthread_mutex_unlock(&philo->meal_mutex);
	log_action(philo, "is eating");
	msleep_precise(philo->rules->time_to_eat, philo->rules);
	pthread_mutex_unlock(philo->left_fork);
	if (philo->left_fork != philo->right_fork)
		pthread_mutex_unlock(philo->right_fork);
}

static void	sleep_and_think(t_philo *philo)
{
	log_action(philo, "is sleeping");
	msleep_precise(philo->rules->time_to_sleep, philo->rules);
	log_action(philo, "is thinking");
	if (philo->rules->philo_count % 2 == 1)
		msleep_precise(philo->rules->time_to_eat / 2, philo->rules);
}

static int	all_fed(t_rules *rules, t_philo *philos)
{
	int	i;

	if (rules->meals_required < 0)
		return (0);
	i = 0;
	while (i < rules->philo_count)
	{
		pthread_mutex_lock(&philos[i].meal_mutex);
		if (philos[i].meals_eaten < rules->meals_required)
		{
			pthread_mutex_unlock(&philos[i].meal_mutex);
			return (0);
		}
		pthread_mutex_unlock(&philos[i].meal_mutex);
		i++;
	}
	return (1);
}

static void	*monitor_routine(void *arg)
{
	t_monitor_args	*data;
	int				i;
	long long		now;

	data = (t_monitor_args *)arg;
	while (!get_stop(data->rules))
	{
		i = 0;
		while (i < data->rules->philo_count && !get_stop(data->rules))
		{
			pthread_mutex_lock(&data->philos[i].meal_mutex);
			now = now_ms();
			if (now - data->philos[i].last_meal >= data->rules->time_to_die)
			{
				log_death(&data->philos[i]);
				pthread_mutex_unlock(&data->philos[i].meal_mutex);
				return (NULL);
			}
			pthread_mutex_unlock(&data->philos[i].meal_mutex);
			i++;
		}
		if (all_fed(data->rules, data->philos))
		{
			set_stop(data->rules, 1);
			return (NULL);
		}
		usleep(100);
	}
	return (NULL);
}

static void	*philo_routine(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	if (philo->rules->philo_count == 1)
	{
		handle_single_philo(philo);
		return (NULL);
	}
	if (philo->id % 2 == 0)
		usleep((useconds_t)(philo->rules->time_to_eat * 500));
	while (!get_stop(philo->rules))
	{
		lock_forks(philo);
		if (philo->left_fork == philo->right_fork)
			break ;
		eat(philo);
		if (get_stop(philo->rules))
			break ;
		sleep_and_think(philo);
	}
	return (NULL);
}

int	run_simulation(t_rules *rules, t_philo *philos)
{
	pthread_t	monitor;
	t_monitor_args	args;
	int				i;
	int				created;

	rules->start_time = now_ms();
	i = 0;
	while (i < rules->philo_count)
	{
		pthread_mutex_lock(&philos[i].meal_mutex);
		philos[i].last_meal = rules->start_time;
		pthread_mutex_unlock(&philos[i].meal_mutex);
		i++;
	}
	created = 0;
	i = 0;
	while (i < rules->philo_count)
	{
		if (pthread_create(&philos[i].thread, NULL, philo_routine, &philos[i]) != 0)
		{
			set_stop(rules, 1);
			break ;
		}
		created++;
		i++;
	}
	if (created != rules->philo_count)
	{
		i = 0;
		while (i < created)
		{
			pthread_join(philos[i].thread, NULL);
			i++;
		}
		return (0);
	}
	args.rules = rules;
	args.philos = philos;
	if (pthread_create(&monitor, NULL, monitor_routine, &args) != 0)
	{
		set_stop(rules, 1);
		i = 0;
		while (i < rules->philo_count)
		{
			pthread_join(philos[i].thread, NULL);
			i++;
		}
		return (0);
	}
	i = 0;
	while (i < rules->philo_count)
	{
		pthread_join(philos[i].thread, NULL);
		i++;
	}
	pthread_join(monitor, NULL);
	return (1);
}
