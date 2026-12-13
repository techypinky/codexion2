/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zbakar <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 13:52:42 by zbakar            #+#    #+#             */
/*   Updated: 2026/12/12 14:50:02 by zbakar           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

long long	get_time_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((long long)tv.tv_sec * 1000 + tv.tv_usec / 1000);
}

long long	get_rel_time(t_manager *mng)
{
	return (get_time_ms() - mng->start_timestamp);
}

static void	make_timeout(struct timespec *ts, int ms)
{
	clock_gettime(CLOCK_REALTIME, ts);
	ts->tv_sec += ms / 1000;
	ts->tv_nsec += (long)(ms % 1000) * 1000000L;
	if (ts->tv_nsec >= 1000000000L)
	{
		ts->tv_sec++;
		ts->tv_nsec -= 1000000000L;
	}
}

void	wait_ms(t_manager *mng, int duration)
{
	long long		end;
	struct timespec	ts;
	unsigned long	generation;

	end = get_rel_time(mng) + duration;
	pthread_mutex_lock(&mng->state_mutex);
	while (!mng->is_ended && get_rel_time(mng) < end)
	{
		generation = mng->state_event.generation;
		make_timeout(&ts, 1);
		event_wait_locked(mng, generation, &ts);
	}
	pthread_mutex_unlock(&mng->state_mutex);
}
