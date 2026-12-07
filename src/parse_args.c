/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_args.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbalderr <lbalderr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 13:42:23 by lbalderr          #+#    #+#             */
/*   Updated: 2026/12/07 17:16:00 by lbalderr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include <limits.h>
#include <string.h>

static int	parse_strict_long(const char *str, long min_val, long *out)
{
	long	res;
	int		digit;
	int		i;

	if (!str || !str[0])
		return (-1);
	res = 0;
	i = 0;
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (-1);
		digit = str[i] - '0';
		if (res > (LONG_MAX - digit) / 10)
			return (-1);
		res = (res * 10) + digit;
		i++;
	}
	if (res < min_val)
		return (-1);
	*out = res;
	return (0);
}

static int	parse_sched(const char *str, t_sched *sched)
{
	if (!str)
		return (-1);
	if (strcmp(str, "fifo") == 0)
		*sched = CODEX_FIFO;
	else if (strcmp(str, "edf") == 0)
		*sched = CODEX_EDF;
	else
		return (-1);
	return (0);
}

static int	parse_durations(char **argv, t_config *cfg)
{
	if (parse_strict_long(argv[2], 0, &cfg->time_to_burnout) != 0)
		return (-1);
	if (parse_strict_long(argv[3], 0, &cfg->time_to_compile) != 0)
		return (-1);
	if (parse_strict_long(argv[4], 0, &cfg->time_to_debug) != 0)
		return (-1);
	if (parse_strict_long(argv[5], 0, &cfg->time_to_refactor) != 0)
		return (-1);
	return (0);
}

int	parse_args(int argc, char **argv, t_config *cfg)
{
	long	coders;
	long	compiles;

	if (argc != 9 || !argv || !cfg)
		return (-1);
	if (parse_strict_long(argv[1], 1, &coders) != 0 || coders > INT_MAX)
		return (-1);
	cfg->num_coders = (int)coders;
	if (parse_durations(argv, cfg) != 0)
		return (-1);
	if (parse_strict_long(argv[6], 1, &compiles) != 0 || compiles > INT_MAX)
		return (-1);
	cfg->required_compiles = (int)compiles;
	if (parse_strict_long(argv[7], 0, &cfg->dongle_cooldown) != 0)
		return (-1);
	if (parse_sched(argv[8], &cfg->sched) != 0)
		return (-1);
	return (0);
}
