#include "codexion.h"

static int *prep(char **av, t_list **collector)
{
	int	*data;
	int	i;

	i = 0;
	if (check_args(av, collector) == (-1))
		ft_error(collector, "Invalid program arg(s).");
	data = (int *)ft_malloc(sizeof(int) * 8, collector);
	while (i <= 7)
	{
		if (i == 7)
		{
			if (!ft_strcmp(av[i + 1], "edf"))
				data[i] = 0;
			else if (!ft_strcmp(av[i + 1], "fifo"))
				data[i] = 1;
			break;
		}
		data[i] = ft_atoi(ft_strtrim(av[i + 1], "+0", collector));
		i++;
	}

	return (data);
}

int	main(int ac, char **av)
{
	t_list	*collector;
	int	*data;
	t_sim *sim;

	collector = NULL;
	if (ac != 9)
		ft_error(&collector, "Invalid arg count.");
	data = prep(av, &collector);
	sim = init_sim(data, &collector);
	init_coders(sim, sim->data[0]);
	init_dongles(sim, sim->data[0]);
	run_simulation(sim);
	cleanup_sim(sim);
	free_all(&collector);
	return (0);
}
