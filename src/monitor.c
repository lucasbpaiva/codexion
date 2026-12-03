/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbalderr <lbalderr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 15:55:33 by lbalderr          #+#    #+#             */
/*   Updated: 2026/12/03 15:55:37 by lbalderr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	trigger_burnout(t_sim *sim, int coder_id)
{
	log_status(sim, coder_id, LOG_BURNOUT);
	wake_all_dongles(sim);
}

static int	check_burnouts(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->cfg.num_coders)
	{
		if (get_time_ms() >= get_deadline(&sim->coders[i]))
		{
			trigger_burnout(sim, sim->coders[i].id);
			return (1);
		}
		i++;
	}
	return (0);
}

static int	check_quota(t_sim *sim)
{
	if (all_coders_done(sim))
	{
		request_stop(sim);
		wake_all_dongles(sim);
		return (1);
	}
	return (0);
}

void	*monitor_routine(void *arg)
{
	t_sim	*sim;

	sim = (t_sim *)arg;
	while (!is_stopped(sim))
	{
		if (check_burnouts(sim) || check_quota(sim))
			break ;
		usleep(500);
	}
	return (NULL);
}
