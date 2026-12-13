/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zbakar <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 13:39:29 by zbakar            #+#    #+#             */
/*   Updated: 2026/12/12 13:43:41 by zbakar           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

static void	short_monitor_wait(t_manager *mng)
{
	struct timespec	ts;
	unsigned long	generation;

	generation = mng->state_event.generation;
	clock_gettime(CLOCK_REALTIME, &ts);
	ts.tv_nsec += 1000000L;
	if (ts.tv_nsec >= 1000000000L)
	{
		ts.tv_sec++;
		ts.tv_nsec -= 1000000000L;
	}
	event_wait_locked(mng, generation, &ts);
}

static int	all_finished(t_manager *mng)
{
	int	i;

	i = 0;
	while (i < mng->arg->number_of_coders)
	{
		if (!mng->coders[i].finished)
			return (0);
		i++;
	}
	return (1);
}

static t_coder	*find_burnout(t_manager *mng, long long now)
{
	int	i;

	i = 0;
	while (i < mng->arg->number_of_coders)
	{
		if (!mng->coders[i].finished && now >= mng->coders[i].deadline)
			return (&mng->coders[i]);
		i++;
	}
	return (NULL);
}

static int	check_end_conditions(t_manager *mng, long long now)
{
	t_coder	*burned;

	burned = find_burnout(mng, now);
	if (burned)
	{
		mng->is_ended = true;
		log_event(mng, burned, "burned out");
		event_notify_locked(mng);
		return (1);
	}
	if (all_finished(mng))
	{
		mng->is_ended = true;
		event_notify_locked(mng);
		return (1);
	}
	return (0);
}

void	*monitor_routine(void *arg)
{
	t_manager	*mng;
	long long	now;

	mng = arg;
	pthread_mutex_lock(&mng->state_mutex);
	while (!mng->is_ended)
	{
		now = get_rel_time(mng);
		if (check_end_conditions(mng, now))
			break ;
		short_monitor_wait(mng);
	}
	pthread_mutex_unlock(&mng->state_mutex);
	return (NULL);
}
