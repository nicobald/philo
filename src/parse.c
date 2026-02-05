#include "philo.h"

static int	parse_int(const char *str, int *out)
{
	long long	value;

	value = ft_atoi(str);
	if (value <= 0 || value > 2147483647)
		return (0);
	*out = (int)value;
	return (1);
}

int	parse_args(int argc, char **argv, t_rules *rules)
{
	memset(rules, 0, sizeof(t_rules));
	rules->meals_required = -1;
	if (argc != 5 && argc != 6)
		return (0);
	if (!parse_int(argv[1], &rules->philo_count)
		|| !parse_int(argv[2], &rules->time_to_die)
		|| !parse_int(argv[3], &rules->time_to_eat)
		|| !parse_int(argv[4], &rules->time_to_sleep))
		return (0);
	if (argc == 6 && !parse_int(argv[5], &rules->meals_required))
		return (0);
	return (1);
}
