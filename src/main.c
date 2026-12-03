/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbalderr <lbalderr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 12:26:49 by lbalderr          #+#    #+#             */
/*   Updated: 2026/12/03 17:41:22 by lbalderr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include <string.h>

static int	print_usage(void)
{
	const char	*msg;

	msg = "Usage: ./codexion number_of_coders time_to_burnout "
		"time_to_compile time_to_debug time_to_refactor "
		"number_of_compiles_required dongle_cooldown scheduler\n";
	write(2, msg, strlen(msg));
	return (1);
}

static int	init_sim(t_sim *sim, t_config cfg)
{
	memset(sim, 0, sizeof(t_sim));
	sim->cfg = cfg;
	if (init_sync(sim) != 0)
		return (cleanup_sim(sim, -1));
	if (init_dongles(sim) != 0)
		return (cleanup_sim(sim, -1));
	if (init_coders(sim) != 0)
		return (cleanup_sim(sim, -1));
	return (0);
}

int	main(int argc, char **argv)
{
	t_config	cfg;
	t_sim		sim;

	if (parse_args(argc, argv, &cfg) != 0)
		return (print_usage());
	if (init_sim(&sim, cfg) != 0)
	{
		write(2, "Error: simulation initialization failed\n", 40);
		return (1);
	}
	if (threads_start(&sim) != 0)
	{
		write(2, "Error: thread creation failed\n", 30);
		return (cleanup_sim(&sim, 1));
	}
	threads_join(&sim);
	return (cleanup_sim(&sim, 0));
}
