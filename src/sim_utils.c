#include "codexion.h"

t_sim	*init_sim(int *data, t_list **collector)
{
	t_sim	*sim;
	int	n;
	struct timeval	tv;
	
	n = data[0];
	sim = (t_sim *)ft_malloc(sizeof(t_sim), collector);
	sim->data = data;
	sim->coders = (t_coder *)ft_malloc(sizeof(t_coder) * n, collector);
	sim->dongles = (t_dongle *)ft_malloc(sizeof(t_dongle) * n, collector);
	gettimeofday(&tv, NULL);
	sim->sim_start_time = (long)tv.tv_sec * 1000 + tv.tv_usec / 1000;
	sim->stop_flag = 0;
	pthread_mutex_init(&sim->log_mutex, NULL);
	pthread_mutex_init(&sim->stop_mutex, NULL);
	pthread_cond_init(&sim->stop_cond, NULL);
	init_dongles(sim, n);
	init_coders(sim, n);
	return (sim);
}

void	init_dongles(t_sim *sim, int n)
{
	int	i;

	i = 0;
	while (i < n)
	{
		sim->dongles[i].id = i + 1;
		sim->dongles[i].state = 0;
		sim->dongles[i].available_at = 0;
		sim->dongles[i].granted_to = 0;
		sim->dongles[i].wait_queue.size = 0;
		sim->dongles[i].dongle_cd = sim->data[6];
		sim->dongles[i].wait_queue.scheduler = sim->data[7];
		sim->dongles[i].wait_queue.time_to_burnout = sim->data[1];
		pthread_mutex_init(&sim->dongles[i].lock, NULL);
		pthread_cond_init(&sim->dongles[i].cond, NULL);
		i++;
	}
}

void	init_coders(t_sim *sim, int n)
{
	int	i;

	i = 0;
	while (i < n)
	{
		sim->coders[i].id = i + 1;
		sim->coders[i].sim = sim;
		sim->coders[i].state = 0;
		sim->coders[i].compiles_done = 0;
		sim->coders[i].request_arrival_time = 0;
		sim->coders[i].last_compile_start = 0;
		sim->coders[i].left_dongle = &sim->dongles[i];
		sim->coders[i].right_dongle = &sim->dongles[(i + 1) % n];
		pthread_mutex_init(&sim->coders[i].state_mutex, NULL);
		i++;
	}
}

void	run_simulation(t_sim *sim)
{
	pthread_t	monitor;
	int	i;
	int	n;

	n = sim->data[0];
	i = 0;
	while (i < n)
	{
		pthread_create(&sim->coders[i].thread, NULL,
			coder_routine, &sim->coders[i]);
		i++;
	}
	pthread_create(&monitor, NULL, monitor_routine, sim);
	i = 0;
	while (i < n)
		pthread_join(sim->coders[i++].thread, NULL);
	pthread_join(monitor, NULL);
}

void	cleanup_sim(t_sim *sim)
{
	int	i;
	int	n;

	n = sim->data[0];
	i = 0;
	while (i < n)
	{
		pthread_mutex_destroy(&sim->dongles[i].lock);
		pthread_cond_destroy(&sim->dongles[i].cond);
		pthread_mutex_destroy(&sim->coders[i].state_mutex);
		i++;
	}
	pthread_mutex_destroy(&sim->log_mutex);
	pthread_cond_destroy(&sim->stop_cond);
	pthread_mutex_destroy(&sim->stop_mutex);
}