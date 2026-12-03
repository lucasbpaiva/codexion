/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   threads.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbalderr <lbalderr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 17:30:23 by lbalderr          #+#    #+#             */
/*   Updated: 2026/12/03 17:30:35 by lbalderr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	stamp_start_time(t_sim *sim)
{
	int	i;

	sim->start_time = get_time_ms();
	i = 0;
	while (i < sim->cfg.num_coders)
	{
		sim->coders[i].last_compile_start = sim->start_time;
		i++;
	}
}

static void	join_coders(t_sim *sim, int count)
{
	int	i;

	i = 0;
	while (i < count)
	{
		pthread_join(sim->coders[i].thread, NULL);
		i++;
	}
}

int	threads_start(t_sim *sim)
{
	int	i;

	stamp_start_time(sim);
	i = 0;
	while (i < sim->cfg.num_coders)
	{
		if (pthread_create(&sim->coders[i].thread, NULL,
				coder_routine, &sim->coders[i]) != 0)
		{
			request_stop(sim);
			wake_all_dongles(sim);
			join_coders(sim, i);
			return (-1);
		}
		i++;
	}
	if (pthread_create(&sim->monitor, NULL, monitor_routine, sim) != 0)
	{
		request_stop(sim);
		wake_all_dongles(sim);
		join_coders(sim, sim->cfg.num_coders);
		return (-1);
	}
	return (0);
}

void	threads_join(t_sim *sim)
{
	pthread_join(sim->monitor, NULL);
	join_coders(sim, sim->cfg.num_coders);
}
