/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprint.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zbakar <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 13:45:00 by zbakar            #+#    #+#             */
/*   Updated: 2026/12/12 13:45:09 by zbakar           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

void	log_event(t_manager *mng, t_coder *coder, const char *message)
{
	pthread_mutex_lock(&mng->printf_mutex);
	printf("%lld %d %s\n", get_rel_time(mng), coder->id, message);
	pthread_mutex_unlock(&mng->printf_mutex);
}
