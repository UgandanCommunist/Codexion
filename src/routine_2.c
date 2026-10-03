#include "codexion.h"

static int	coder_has_burned_out(t_sim *sim, t_coder *coder)
{
	int	deadline;
	int burned;

	pthread_mutex_lock(&coder->state_mutex);
	deadline = coder->last_compile_start + sim->data[1];
	burned = (coder->state != 1 && now_elapsed_ms(sim) >= deadline);
	pthread_mutex_unlock(&coder->state_mutex);
	return (burned);
}

int	coder_reached_quota(t_sim *sim, t_coder *coder)
{
	int	done;

	pthread_mutex_lock(&coder->state_mutex);
	done = coder->compiles_done;
	pthread_mutex_unlock(&coder->state_mutex);
	return (done >= sim->data[5]);
}

static int	check_all_coders(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->data[0])
	{
		if (coder_has_burned_out(sim, &sim->coders[i]))
		{
			log_state(sim, sim->coders[i].id, "burned out");
			return (1);
		}
		i++;
	}
	return (0);
}

void	maybe_finish_sim(t_sim *sim)
{
	if (all_coders_done(sim))
		set_stop_flag(sim, sim->data[0]);
}

void	*monitor_routine(void *arg)
{
	t_sim	*sim;

	sim = (t_sim *)arg;
	while (!sim_should_stop(sim))
	{
		if (check_all_coders(sim))
		{
			set_stop_flag(sim, sim->data[0]);
			return (NULL);
		}
		usleep(2000);
	}
	return (NULL);
}