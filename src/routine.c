#include "codexion.h"

static void	set_coder_state(t_coder *coder, int state)
{
	pthread_mutex_lock(&coder->state_mutex);
	coder->state = state;
	pthread_mutex_unlock(&coder->state_mutex);
}

static int	do_compile_phase(t_sim *sim, t_coder *coder)
{
	acquire_dongles(sim, coder);
	if (sim_should_stop(sim))
		return (0);
	pthread_mutex_lock(&coder->state_mutex);
	coder->state = 1;
	coder->last_compile_start = now_elapsed_ms(sim);
	pthread_mutex_unlock(&coder->state_mutex);
	log_state(sim, coder->id, "is compiling");
	usleep(sim->data[2] * 1000);
	release_dongles(sim, coder);
	pthread_mutex_lock(&coder->state_mutex);
	coder->compiles_done++;
	pthread_mutex_unlock(&coder->state_mutex);
	return (1);
}
static void	interruptible_sleep(t_sim *sim, int ms)
{
	int	slept;

	slept = 0;
	while (slept < ms && !sim_should_stop(sim))
	{
		usleep(1000);
		slept++;
	}
}
static void	debug_and_refactor(t_sim *sim, t_coder *coder)
{
	set_coder_state(coder, 2); // 2 == debugging
	log_state(sim, coder->id, "is debugging");
	interruptible_sleep(sim, sim->data[3]);
	if (sim_should_stop(sim))
		return ;
	set_coder_state(coder, 3); // 3 == refactoring
	log_state(sim, coder->id, "is refactoring");
	interruptible_sleep(sim, sim->data[4]);
}

void	*coder_routine(void *arg)
{
	t_coder *coder;
	t_sim	*sim;

	coder = (t_coder *)arg;
	sim = coder->sim;
	while (!sim_should_stop(sim))
	{
		if (!do_compile_phase(sim, coder))
			break ;
		if (sim_should_stop(sim))
			break ;
		if (all_coders_done(sim))
		{
			set_stop_flag(sim, sim->data[0]);
			break ;
		}
		debug_and_refactor(sim, coder);
	}
	return (NULL);
}