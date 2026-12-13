/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zbakar <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 13:04:18 by zbakar            #+#    #+#             */
/*   Updated: 2026/12/12 15:22:29 by zbakar           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

static void	free_dongles(t_manager *mng)
{
	int	i;

	if (!mng->dongles)
		return ;
	i = 0;
	while (i < mng->dongles_initialized)
	{
		pthread_mutex_destroy(&mng->dongles[i].mutex);
		free(mng->dongles[i].heap);
		i++;
	}
}

static void	destroy_sync(t_manager *mng)
{
	if (mng->cond_initialized)
		pthread_cond_destroy(&mng->state_cond);
	if (mng->printf_mutex_initialized)
		pthread_mutex_destroy(&mng->printf_mutex);
	if (mng->state_mutex_initialized)
		pthread_mutex_destroy(&mng->state_mutex);
}

void	free_all(t_manager *mng)
{
	if (!mng)
		return ;
	free_dongles(mng);
	free(mng->coders);
	free(mng->dongles);
	free(mng->coders_threads);
	free(mng->routine_args);
	free(mng->arg);
	destroy_sync(mng);
	free(mng);
}
