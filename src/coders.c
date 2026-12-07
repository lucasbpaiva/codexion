/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coders.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbalderr <lbalderr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 14:54:43 by lbalderr          #+#    #+#             */
/*   Updated: 2026/12/07 14:53:22 by lbalderr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
** Handles the N == 1 edge case where only one dongle exists in the simulation.
** Acquires the single dongle once, logs the take, waits until the monitor
** signals burnout, and releases the dongle before exiting.
*/
static void	*lone_coder(t_coder *coder)
{
	int	err;

	pthread_mutex_lock(&coder->first_dongle->mutex);
	err = is_stopped(coder->sim);
	if (!err)
		err = dongle_enqueue(coder, coder->first_dongle);
	pthread_mutex_unlock(&coder->first_dongle->mutex);
	if (err != 0 || dongle_acquire(coder, coder->first_dongle) != 0)
		return (NULL);
	while (!is_stopped(coder->sim))
		usleep(500);
	dongle_release(coder->first_dongle, coder->sim->cfg.dongle_cooldown);
	return (NULL);
}

static void	do_compile(t_coder *coder)
{
	t_sim	*sim;

	sim = coder->sim;
	if (is_stopped(sim))
		return ;
	reset_compile_timer(coder);
	log_event(sim, coder->id, LOG_COMPILE);
	precise_sleep(sim, sim->cfg.time_to_compile);
	increment_compile_count(coder);
}

static void	do_debug(t_coder *coder)
{
	t_sim	*sim;

	sim = coder->sim;
	if (is_stopped(sim))
		return ;
	log_event(sim, coder->id, LOG_DEBUG);
	precise_sleep(sim, sim->cfg.time_to_debug);
}

static void	do_refactor(t_coder *coder)
{
	t_sim	*sim;

	sim = coder->sim;
	if (is_stopped(sim))
		return ;
	log_event(sim, coder->id, LOG_REFACTOR);
	precise_sleep(sim, sim->cfg.time_to_refactor);
}

void	*coder_routine(void *arg)
{
	t_coder	*coder;

	coder = (t_coder *)arg;
	if (coder->sim->cfg.num_coders == 1)
		return (lone_coder(coder));
	if (coder->id % 2 == 0)
		precise_sleep(coder->sim, coder->sim->cfg.time_to_compile / 2);
	while (!is_stopped(coder->sim))
	{
		if (take_dongles(coder) != 0)
			break ;
		do_compile(coder);
		release_dongles(coder);
		do_debug(coder);
		do_refactor(coder);
	}
	return (NULL);
}
