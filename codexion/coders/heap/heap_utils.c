#include "../codexion.h"

static int	before(t_manager *mng, t_request a, t_request b)
{
	if (mng->arg->scheduler == 0)
		return (a.sequence < b.sequence);
	if (a.deadline != b.deadline)
		return (a.deadline < b.deadline);
	if (a.sequence != b.sequence)
		return (a.sequence < b.sequence);
	return (a.coder->id < b.coder->id);
}

static void	swap_request(t_request *a, t_request *b)
{
	t_request	tmp;

	tmp = *a;
	*a = *b;
	*b = tmp;
}

void	sift_up(t_manager *mng, t_dongle *d, int i)
{
	int	parent;

	while (i > 0)
	{
		parent = (i - 1) / 2;
		if (!before(mng, d->heap[i], d->heap[parent]))
			break ;
		swap_request(&d->heap[i], &d->heap[parent]);
		i = parent;
	}
}

void	sift_down(t_manager *mng, t_dongle *d, int i)
{
	int	child;

	while (2 * i + 1 < d->heap_size)
	{
		child = 2 * i + 1;
		if (child + 1 < d->heap_size
			&& before(mng, d->heap[child + 1], d->heap[child]))
			child++;
		if (!before(mng, d->heap[child], d->heap[i]))
			break ;
		swap_request(&d->heap[i], &d->heap[child]);
		i = child;
	}
}
void	heap_remove_at(t_manager *mng, t_dongle *d, int i)
{
	d->heap_size--;
	if (i == d->heap_size)
		return ;
	d->heap[i] = d->heap[d->heap_size];
	if (i > 0 && before(mng, d->heap[i], d->heap[(i - 1) / 2]))
		sift_up(mng, d, i);
	else
		sift_down(mng, d, i);
}
