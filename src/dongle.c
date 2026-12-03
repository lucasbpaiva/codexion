/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbalderr <lbalderr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 15:36:35 by lbalderr          #+#    #+#             */
/*   Updated: 2026/12/03 13:34:10 by lbalderr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/* Precondition: dongle->mutex must be locked by caller. */
static int	dongle_enqueue(t_coder *coder, t_dongle *dongle)
{
	t_heap_node	node;

	node.coder_id = coder->id;
	node.ticket = dongle->next_ticket++;
	if (coder->sim->cfg.sched == SCHED_EDF)
		node.priority_key = get_deadline(coder);
	else
		node.priority_key = node.ticket;
	return (heap_push(&dongle->queue, node));
}

static int	dongle_ready(t_coder *coder, t_dongle *dongle)
{
	t_heap_node	top;

	if (dongle->holder != -1)
		return (0);
	if (heap_peek(&dongle->queue, &top) != 0 || top.coder_id != coder->id)
		return (0);
	if (get_time_ms() < dongle->available_at)
		return (0);
	return (1);
}

static int	dongle_wait(t_coder *coder, t_dongle *dongle)
{
	t_heap_node		top;
	struct timespec	ts;

	while (!is_stopped(coder->sim) && !dongle_ready(coder, dongle))
	{
		if (dongle->holder == -1 && heap_peek(&dongle->queue, &top) == 0
			&& top.coder_id == coder->id)
		{
			ts = ms_to_abs_timespec(dongle->available_at);
			pthread_cond_timedwait(&dongle->cond, &dongle->mutex, &ts);
		}
		else
			pthread_cond_wait(&dongle->cond, &dongle->mutex);
	}
	if (is_stopped(coder->sim))
		return (-1);
	return (0);
}

int	dongle_acquire(t_coder *coder, t_dongle *dongle)
{
	pthread_mutex_lock(&dongle->mutex);
	if (is_stopped(coder->sim) || dongle_enqueue(coder, dongle) != 0)
	{
		pthread_mutex_unlock(&dongle->mutex);
		return (-1);
	}
	if (dongle_wait(coder, dongle) != 0)
	{
		pthread_mutex_unlock(&dongle->mutex);
		return (-1);
	}
	heap_pop(&dongle->queue, NULL);
	dongle->holder = coder->id;
	pthread_mutex_unlock(&dongle->mutex);
	log_status(coder->sim, coder->id, LOG_TAKE);
	return (0);
}

void	dongle_release(t_dongle *dongle, long cooldown)
{
	if (!dongle)
		return ;
	pthread_mutex_lock(&dongle->mutex);
	dongle->holder = -1;
	dongle->available_at = get_time_ms() + cooldown;
	pthread_cond_broadcast(&dongle->cond);
	pthread_mutex_unlock(&dongle->mutex);
}
