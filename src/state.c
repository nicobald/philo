#include "philo.h"

int	get_stop(t_rules *rules)
{
	int	value;

	pthread_mutex_lock(&rules->stop_mutex);
	value = rules->stop;
	pthread_mutex_unlock(&rules->stop_mutex);
	return (value);
}

void	set_stop(t_rules *rules, int value)
{
	pthread_mutex_lock(&rules->stop_mutex);
	rules->stop = value;
	pthread_mutex_unlock(&rules->stop_mutex);
}
