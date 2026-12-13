/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zbakar <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 12:59:24 by zbakar            #+#    #+#             */
/*   Updated: 2026/12/12 13:01:27 by zbakar           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	main(int argc, char **argv)
{
	t_manager	*mng;

	mng = init_manager(argc, argv);
	if (!mng)
	{
		fprintf(
			stderr, "Error: invalid arguments or initialization failure.\n"
			);
		return (1);
	}
	if (!start_simulation(mng))
	{
		free_all(mng);
		return (1);
	}
	free_all(mng);
	return (0);
}
