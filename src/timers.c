#include "codexion.h"

int	now_elapsed_ms(t_sim *sim)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((int)(((long)tv.tv_sec * 1000 + tv.tv_usec / 1000) - sim->sim_start_time));
}

struct timespec	ms_to_timespec(long ep_ms)
{
	struct timespec	ts;

	ts.tv_sec = ep_ms / 1000;
	ts.tv_nsec = (ep_ms % 1000) * 1000000L;
	return (ts);
}

int	sim_should_stop(t_sim *sim)
{
	int	flag;

	pthread_mutex_lock(&sim->stop_mutex);
	flag = sim->stop_flag;
	pthread_mutex_unlock(&sim->stop_mutex);
	return (flag);
}

void	set_stop_flag(t_sim *sim, int num_dongles)
{
	int	i;

	i = 0;
	pthread_mutex_lock(&sim->stop_mutex);
	sim->stop_flag = 1;
	pthread_cond_broadcast(&sim->stop_cond);
	pthread_mutex_unlock(&sim->stop_mutex);
	while (i < num_dongles)
	{
		pthread_mutex_lock(&sim->dongles[i].lock);
		pthread_cond_broadcast(&sim->dongles[i].cond);
		pthread_mutex_unlock(&sim->dongles[i].lock);
		i++;
	}
}

void	log_state(t_sim *sim, int coder_id, const char *msg)
{
	pthread_mutex_lock(&sim->log_mutex);
	printf("%d %d %s\n", now_elapsed_ms(sim), coder_id, msg);
	pthread_mutex_unlock(&sim->log_mutex);
}