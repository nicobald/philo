#include "philo.h"

static void	print_usage(void)
{
	ft_putstr_fd("Usage: ./philo nbr_philos time_die time_eat time_sleep [meals]\n", 2);
}

int	main(int argc, char **argv)
{
	t_rules	rules;
	t_philo	*philos;

	philos = NULL;
	if (!parse_args(argc, argv, &rules))
	{
		print_usage();
		return (1);
	}
	if (!init_simulation(&rules, &philos))
	{
		ft_putstr_fd("Error: initialization failed\n", 2);
		return (1);
	}
	if (!run_simulation(&rules, philos))
		ft_putstr_fd("Error: simulation failed\n", 2);
	cleanup_simulation(&rules, philos);
	return (0);
}
