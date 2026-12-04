/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   logger.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbalderr <lbalderr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:38:43 by lbalderr          #+#    #+#             */
/*   Updated: 2026/12/04 11:22:55 by lbalderr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include <stdio.h>
#include <string.h>

void	log_event(t_sim *sim, int coder_id, const char *msg)
{
	long	ts;

	pthread_mutex_lock(&sim->log_mutex);
	if (!is_stopped(sim))
	{
		if (strcmp(msg, LOG_BURNOUT) == 0)
			request_stop(sim);
		ts = get_time_ms() - sim->start_time;
		printf("%ld %d %s\n", ts, coder_id, msg);
	}
	pthread_mutex_unlock(&sim->log_mutex);
}
