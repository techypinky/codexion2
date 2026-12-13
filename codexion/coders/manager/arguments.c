/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   arguments.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zbakar <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 13:34:36 by zbakar            #+#    #+#             */
/*   Updated: 2026/12/12 13:35:21 by zbakar           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

static int	is_number(const char *s)
{
	int	i;

	if (!s || !s[0])
		return (0);
	i = 0;
	while (s[i])
	{
		if (s[i] < '0' || s[i] > '9')
			return (0);
		i++;
	}
	return (1);
}

static int	parse_nonnegative(const char *s, int *value)
{
	long long	n;
	int	i;
	int	digit;

	if (!is_number(s))
		return (0);
	n = 0;
	i = 0;
	while (s[i])
	{
		digit = s[i] - '0';
		if (n > (INT_MAX - digit) / 10)
			return (0);
		n = n * 10 + digit;
		i++;
	}
	*value = (int)n;
	return (1);
}

t_args	*get_args(int argc, char **argv)
{
	t_args	*a;

	if (argc != 9)
		return (NULL);
	a = malloc(sizeof(t_args));
	if (!a)
		return (NULL);
	if (!parse_nonnegative(argv[1], &a->number_of_coders)
		|| a->number_of_coders == 0
		|| !parse_nonnegative(argv[2], &a->time_to_burnout)
		|| !parse_nonnegative(argv[3], &a->time_to_compile)
		|| !parse_nonnegative(argv[4], &a->time_to_debug)
		|| !parse_nonnegative(argv[5], &a->time_to_refactor)
		|| !parse_nonnegative(argv[6], &a->number_of_compiles_required)
		|| !parse_nonnegative(argv[7], &a->dongle_cooldown)
		|| (strcmp(argv[8], "fifo") && strcmp(argv[8], "edf")))
		return (free(a), NULL);
	a->scheduler = (strcmp(argv[8], "edf") == 0);
	return (a);
}
