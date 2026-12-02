/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbalderr <lbalderr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 11:58:05 by lbalderr          #+#    #+#             */
/*   Updated: 2026/12/02 11:58:13 by lbalderr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	init_sync(t_sim *sim)
{
	if (pthread_mutex_init(&sim->stop_mutex, NULL) != 0)
		return (-1);
	sim->sync_ready = 1;
	if (pthread_mutex_init(&sim->log_mutex, NULL) != 0)
		return (-1);
	sim->sync_ready = 2;
	return (0);
}

static int	init_one_dongle(t_dongle *d, int id, t_config cfg)
{
	d->id = id;
	d->holder = -1;
	d->available_at = 0;
	d->next_ticket = 0;
	if (pthread_mutex_init(&d->mutex, NULL) != 0)
		return (-1);
	if (pthread_cond_init(&d->cond, NULL) != 0)
	{
		pthread_mutex_destroy(&d->mutex);
		return (-1);
	}
	if (heap_init(&d->queue, cfg.num_coders, cfg.sched) != 0)
	{
		pthread_cond_destroy(&d->cond);
		pthread_mutex_destroy(&d->mutex);
		return (-1);
	}
	return (0);
}

int	init_dongles(t_sim *sim)
{
	int	i;

	sim->dongles = malloc(sizeof(t_dongle) * (size_t)sim->cfg.num_coders);
	if (!sim->dongles)
		return (-1);
	i = 0;
	while (i < sim->cfg.num_coders)
	{
		if (init_one_dongle(&sim->dongles[i], i, sim->cfg) != 0)
			return (-1);
		sim->dongles_ready++;
		i++;
	}
	return (0);
}

static void	assign_dongles(t_sim *sim, t_coder *coder, int idx)
{
	int	left;
	int	right;

	if (sim->cfg.num_coders == 1)
	{
		coder->first_dongle = &sim->dongles[0];
		coder->second_dongle = NULL;
		return ;
	}
	left = idx;
	right = (idx + 1) % sim->cfg.num_coders;
	if (left < right)
	{
		coder->first_dongle = &sim->dongles[left];
		coder->second_dongle = &sim->dongles[right];
	}
	else
	{
		coder->first_dongle = &sim->dongles[right];
		coder->second_dongle = &sim->dongles[left];
	}
}

int	init_coders(t_sim *sim)
{
	int	i;

	sim->coders = malloc(sizeof(t_coder) * (size_t)sim->cfg.num_coders);
	if (!sim->coders)
		return (-1);
	i = 0;
	while (i < sim->cfg.num_coders)
	{
		sim->coders[i].id = i + 1;
		sim->coders[i].last_compile_start = 0;
		sim->coders[i].compile_count = 0;
		sim->coders[i].sim = sim;
		assign_dongles(sim, &sim->coders[i], i);
		if (pthread_mutex_init(&sim->coders[i].state_mutex, NULL) != 0)
			return (-1);
		sim->coders_ready++;
		i++;
	}
	return (0);
}
