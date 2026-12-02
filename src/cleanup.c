/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbalderr <lbalderr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 13:41:18 by lbalderr          #+#    #+#             */
/*   Updated: 2026/12/02 13:43:30 by lbalderr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	destroy_dongles(t_sim *sim)
{
	int	i;

	if (!sim->dongles)
		return ;
	i = 0;
	while (i < sim->dongles_ready)
	{
		heap_destroy(&sim->dongles[i].queue);
		pthread_cond_destroy(&sim->dongles[i].cond);
		pthread_mutex_destroy(&sim->dongles[i].mutex);
		i++;
	}
	free(sim->dongles);
	sim->dongles = NULL;
}

static void	destroy_coders(t_sim *sim)
{
	int	i;

	if (!sim->coders)
		return ;
	i = 0;
	while (i < sim->coders_ready)
	{
		pthread_mutex_destroy(&sim->coders[i].state_mutex);
		i++;
	}
	free(sim->coders);
	sim->coders = NULL;
}

int	cleanup_sim(t_sim *sim, int ret)
{
	if (!sim)
		return (ret);
	destroy_coders(sim);
	destroy_dongles(sim);
	if (sim->sync_ready >= 2)
		pthread_mutex_destroy(&sim->log_mutex);
	if (sim->sync_ready >= 1)
		pthread_mutex_destroy(&sim->stop_mutex);
	sim->sync_ready = 0;
	return (ret);
}
