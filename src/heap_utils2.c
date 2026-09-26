#include "codexion.h"

void	heapifydown(t_heap *pq, int index)
{
	int	smallest;
	int left;
	int	right;

	smallest = index;
	left = 2 * index + 1;
	right = 2 * index + 2;

	if (left < pq->size && compare(pq, pq->arr[left], pq->arr[smallest]) < 0)
		smallest = left;
	if (right < pq->size && compare(pq, pq->arr[right], pq->arr[smallest]) < 0)
		smallest = right;
	if (smallest != index)
	{
		ft_swap(&pq->arr[index], &pq->arr[smallest]);
		heapifydown(pq, smallest);
	}
}

t_coder	*dequeue(t_heap *pq)
{
	t_coder	*coder;

	if (!pq->size)
		return NULL;

	coder = pq->arr[0];
	pq->arr[0] = pq->arr[--pq->size];
	heapifydown(pq, 0);
	return coder;
}

t_coder	*peek(t_heap *pq)
{
	if (!pq->size)
		return NULL;

	return pq->arr[0];
}