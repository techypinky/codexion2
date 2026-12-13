/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   is_end.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zbakar <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 13:03:08 by zbakar            #+#    #+#             */
/*   Updated: 2026/12/12 13:03:27 by zbakar           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

void	event_notify_locked(t_manager *mng)
{
	mng->state_event.generation++;
	pthread_cond_broadcast(&mng->state_cond);
}

void	event_wait_locked(t_manager *mng, unsigned long generation,
	const struct timespec *timeout)
{
	while (!mng->is_ended
		&& generation == mng->state_event.generation)
		if (pthread_cond_timedwait(&mng->state_cond, &mng->state_mutex,
				timeout) != 0)
			break ;
}

void	set_ended(t_manager *mng)
{
	pthread_mutex_lock(&mng->state_mutex);
	mng->is_ended = true;
	event_notify_locked(mng);
	pthread_mutex_unlock(&mng->state_mutex);
}
