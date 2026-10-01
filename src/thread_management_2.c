#include "codexion.h"

static void	order_dongles(t_coder *coder, t_dongle **low, t_dongle **high)
{
	if (coder->left_dongle->id < coder->right_dongle->id)
	{
		*low = coder->left_dongle;
		*high = coder->right_dongle;
	}
	else
	{
		*low = coder->right_dongle;
		*high = coder->left_dongle;
	}
}

void	acquire_dongles(t_sim *sim, t_coder *coder)
{
	t_dongle *low;
	t_dongle *high;

	if (coder->id % 2 == 0)
		interruptible_sleep(sim, 5);
	order_dongles(coder, &low, &high);
	if (low == high)
	{
		while (!sim_should_stop(sim))
			interruptible_sleep(sim, 1000);
		return ;
	}
	request(sim, low, coder);
	if (sim_should_stop(sim))
		return ;
	request(sim, high, coder);
}

int	all_coders_done(t_sim *sim)
{
	int	i;
	int	done;

	i = 0;
	while (i < sim->data[0])
	{
		pthread_mutex_lock(&sim->coders[i].state_mutex);
		done = sim->coders[i].compiles_done;
		pthread_mutex_unlock(&sim->coders[i].state_mutex);
		if (done < sim->data[5])
			return (0);
		i++;
	}
	return (1);
}