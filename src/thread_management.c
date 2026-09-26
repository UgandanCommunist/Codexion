#include "codexion.h"

static void enqueue_coder(t_dongle *dongle, t_coder *coder)
{
	t_coder	*winner;

	enqueue(&dongle->wait_queue, coder);
	if (dongle->state != 1 && dongle->granted_to == 0)
	{
		winner = dequeue(&dongle->wait_queue);
		if (winner)
			dongle->granted_to = winner->id;
		pthread_cond_broadcast(&dongle->cond);
	}
}

static void	wait_for_turn(t_sim *sim, t_dongle *dongle, t_coder *coder)
{
	struct timespec ts;

	while (!sim_should_stop(sim))
	{
		if (dongle->granted_to != coder->id)
			pthread_cond_wait(&dongle->cond, &dongle->lock);
		else if (now_elapsed_ms(sim) < dongle->available_at)
		{
			ts = ms_to_timespec(sim->sim_start_time + dongle->available_at);
			pthread_cond_timedwait(&dongle->cond, &dongle->lock, &ts);
		}
		else
			break ;
	}
}

void	request(t_sim *sim, t_dongle *dongle, t_coder *coder)
{
	pthread_mutex_lock(&dongle->lock);
	coder->request_arrival_time = now_elapsed_ms(sim);
	enqueue_coder(dongle, coder);
	wait_for_turn(sim, dongle, coder);
	if (!sim_should_stop(sim))
	{
		dongle->state = 1;
		log_state(sim, coder->id, "has taken a dongle");
	}
	pthread_mutex_unlock(&dongle->lock);
}

void	release_dongle(t_sim *sim, t_dongle *dongle)
{
	t_coder	*winner;

	pthread_mutex_lock(&dongle->lock);
	dongle->state = 0;
	dongle->available_at = now_elapsed_ms(sim) + dongle->dongle_cd;
	dongle->granted_to = 0;
	winner = dequeue(&dongle->wait_queue);
	if (winner)
		dongle->granted_to = winner->id;
	pthread_cond_broadcast(&dongle->cond);
	pthread_mutex_unlock(&dongle->lock);
}

void	release_dongles(t_sim *sim, t_coder *coder)
{
	release_dongle(sim, coder->right_dongle);
	release_dongle(sim, coder->left_dongle);
}