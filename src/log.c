#include "philo.h"

void	log_action(t_philo *philo, const char *msg)
{
	long long	ts;

	if (get_stop(philo->rules))
		return ;
	pthread_mutex_lock(&philo->rules->print_mutex);
	if (!get_stop(philo->rules))
	{
		ts = elapsed_ms(philo->rules->start_time);
		printf("%lld %d %s\n", ts, philo->id, msg);
	}
	pthread_mutex_unlock(&philo->rules->print_mutex);
}

void	log_death(t_philo *philo)
{
	long long	ts;

	pthread_mutex_lock(&philo->rules->stop_mutex);
	if (philo->rules->stop)
	{
		pthread_mutex_unlock(&philo->rules->stop_mutex);
		return ;
	}
	philo->rules->stop = 1;
	pthread_mutex_unlock(&philo->rules->stop_mutex);
	pthread_mutex_lock(&philo->rules->print_mutex);
	ts = elapsed_ms(philo->rules->start_time);
	printf("%lld %d died\n", ts, philo->id);
	pthread_mutex_unlock(&philo->rules->print_mutex);
}
