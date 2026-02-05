#ifndef PHILO_H
#define PHILO_H

#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/time.h>
#include <pthread.h>
#include <string.h>

typedef struct s_rules
{
	int				philo_count;
	int				time_to_die;
	int				time_to_eat;
	int				time_to_sleep;
	int				meals_required;
	long long		start_time;
	int				stop;
	pthread_mutex_t	stop_mutex;
	pthread_mutex_t	print_mutex;
	pthread_mutex_t	*forks;
}	t_rules;

typedef struct s_philo
{
	int				id;
	int				meals_eaten;
	long long		last_meal;
	pthread_mutex_t	meal_mutex;
	pthread_t		thread;
	t_rules			*rules;
	pthread_mutex_t	*left_fork;
	pthread_mutex_t	*right_fork;
}	t_philo;

int			parse_args(int argc, char **argv, t_rules *rules);
long long	now_ms(void);
long long	elapsed_ms(long long start_ms);
void		msleep_precise(long long duration_ms, t_rules *rules);
int			ft_isdigit(int c);
long long	ft_atoi(const char *str);
size_t		ft_strlen(const char *s);
void		ft_putstr_fd(const char *s, int fd);
int			init_simulation(t_rules *rules, t_philo **philos);
void		cleanup_simulation(t_rules *rules, t_philo *philos);
int			get_stop(t_rules *rules);
void		set_stop(t_rules *rules, int value);
void		log_action(t_philo *philo, const char *msg);
void		log_death(t_philo *philo);
int			run_simulation(t_rules *rules, t_philo *philos);

#endif
