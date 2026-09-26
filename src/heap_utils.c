#include "codexion.h"

void	ft_swap(t_coder **coder_a, t_coder **coder_b)
{
	t_coder	*t;

	t = *coder_a;
	*coder_a = *coder_b;
	*coder_b = t;
}

int	compare(t_heap *pq, t_coder *coder_a, t_coder *coder_b)
{
	int	da;
	int	db;
	int	res;

	if (pq->scheduler == 0) //EDF
	{
		da = coder_a->last_compile_start + pq->time_to_burnout;
		db = coder_b->last_compile_start + pq->time_to_burnout;
		res = (da > db) - (da < db);
	}
	else if (pq->scheduler == 1) //FIFO
	{
		res = (coder_a->request_arrival_time > coder_b->request_arrival_time)
			- (coder_a->request_arrival_time < coder_b->request_arrival_time);
	}
	else
	{
		return (-2);
	}
	if (res != 0)
		return (res);
	return ((coder_a->id > coder_b->id) - (coder_a->id < coder_b->id));
}

void	heapifyup(t_heap *pq, int index)
{
	if (index && compare(pq, pq->arr[(index - 1) / 2], pq->arr[index]) > 0)
	{
		ft_swap(&pq->arr[(index - 1) / 2], &pq->arr[index]);
		heapifyup(pq, (index - 1) / 2);
	}
}
void	enqueue(t_heap *pq, t_coder *coder)
{
	if (pq->size == 2)
		return ;
	pq->arr[pq->size++] = coder;
	heapifyup(pq, pq->size - 1);
}