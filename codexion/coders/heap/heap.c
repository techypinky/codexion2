/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zbakar <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 13:08:00 by zbakar            #+#    #+#             */
/*   Updated: 2026/12/12 14:45:47 by zbakar           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

void	heap_remove(t_manager *mng, t_dongle *d, t_coder *coder)
{
	int	i;

	pthread_mutex_lock(&d->mutex);
	i = 0;
	while (i < d->heap_size && d->heap[i].coder != coder)
		i++;
	if (i < d->heap_size)
		heap_remove_at(mng, d, i);
	pthread_mutex_unlock(&d->mutex);
}

t_coder	*heap_top(t_dongle *d)
{
	t_coder	*coder;

	pthread_mutex_lock(&d->mutex);
	coder = NULL;
	if (d->heap_size > 0)
		coder = d->heap[0].coder;
	pthread_mutex_unlock(&d->mutex);
	return (coder);
}

void heap_push(t_manager *mng, t_dongle *d, t_coder *coder)
{
	int i;

	pthread_mutex_lock(&d->mutex);
	if (d->heap_size >= d->heap_capacity)
	{
		pthread_mutex_unlock(&d->mutex);
		return ;
	}
	i = d->heap_size++;
	d->heap[i].coder = coder;
	d->heap[i].deadline = coder->deadline;
	d->heap[i].sequence = coder->request_sequence;
	sift_up(mng, d, i);
	pthread_mutex_unlock(&d->mutex);
}