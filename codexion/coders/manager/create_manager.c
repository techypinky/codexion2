/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create_manager.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zbakar <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 13:36:57 by zbakar            #+#    #+#             */
/*   Updated: 2026/12/12 13:37:32 by zbakar           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

static int	init_sync(t_manager *mng)
{
	if (pthread_mutex_init(&mng->state_mutex, NULL))
		return (0);
	mng->state_mutex_initialized = true;
	if (pthread_mutex_init(&mng->printf_mutex, NULL))
		return (0);
	mng->printf_mutex_initialized = true;
	if (pthread_cond_init(&mng->state_cond, NULL))
	{
		return (0);
	}
	mng->cond_initialized = true;
	return (1);
}

static int	allocate_arrays(t_manager *mng, int n)
{
	mng->coders = ft_calloc(n, sizeof(t_coder));
	mng->dongles = ft_calloc(n, sizeof(t_dongle));
	mng->coders_threads = ft_calloc(n, sizeof(pthread_t));
	mng->routine_args = ft_calloc(n, sizeof(t_routine_arg));
	if (!mng->coders || !mng->dongles || !mng->coders_threads
		|| !mng->routine_args)
		return (0);
	return (1);
}

static int	init_one(t_manager *mng, int i, int n)
{
	mng->coders[i].id = i + 1;
	mng->coders[i].left_dongle = &mng->dongles[i];
	mng->coders[i].right_dongle = &mng->dongles[(i + 1) % n];
	mng->dongles[i].id = i + 1;
	mng->dongles[i].heap_capacity = n;
	mng->dongles[i].heap = ft_calloc(n, sizeof(t_request));
	if (!mng->dongles[i].heap)
		return (0);
	if (pthread_mutex_init(&mng->dongles[i].mutex, NULL))
		return (free(mng->dongles[i].heap), 0);
	mng->dongles_initialized++;
	return (1);
}

static int	init_arrays(t_manager *mng)
{
	int	i;
	int	n;

	n = mng->arg->number_of_coders;
	if (!allocate_arrays(mng, n))
		return (0);
	i = 0;
	while (i < n)
	{
		if (!init_one(mng, i, n))
			return (0);
		i++;
	}
	return (1);
}

t_manager	*init_manager(int argc, char **argv)
{
	t_manager	*mng;

	mng = ft_calloc(1, sizeof(t_manager));
	if (!mng)
		return (NULL);
	mng->arg = get_args(argc, argv);
	if (!mng->arg || !init_sync(mng) || !init_arrays(mng))
		return (free_all(mng), NULL);
	mng->start_timestamp = get_time_ms();
	mng->next_sequence = 1;	
	{
		int	i;
		i = 0;
		while (i < mng->arg->number_of_coders)
		{
			mng->coders[i].deadline = mng->arg->time_to_burnout;
			mng->coders[i].finished = (mng->arg->number_of_compiles_required == 0);
			i++;
		}
	}
	return (mng);
}
