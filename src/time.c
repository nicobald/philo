#include "philo.h"

long long	now_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((tv.tv_sec * 1000LL) + (tv.tv_usec / 1000));
}

long long	elapsed_ms(long long start_ms)
{
	return (now_ms() - start_ms);
}

void	msleep_precise(long long duration_ms, t_rules *rules)
{
	long long	start;
	long long	elapsed;
	long long	remaining;
	useconds_t	sleep_time;

	start = now_ms();
	while (!get_stop(rules))
	{
		elapsed = now_ms() - start;
		if (elapsed >= duration_ms)
			break ;
		remaining = duration_ms - elapsed;
		if (remaining > 10)
			sleep_time = (useconds_t)(remaining * 500);
		else
			sleep_time = 100;
		usleep(sleep_time);
	}
}
