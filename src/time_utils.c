/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbalderr <lbalderr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 15:04:29 by lbalderr          #+#    #+#             */
/*   Updated: 2026/12/02 15:26:08 by lbalderr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

long	get_time_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((tv.tv_sec * 1000L) + (tv.tv_usec / 1000L));
}

long	sim_time_ms(long start_time)
{
	return (get_time_ms() - start_time);
}

void	precise_sleep(t_sim *sim, long duration_ms)
{
	long	end;
	long	rem;

	if (duration_ms <= 0)
		return ;
	end = get_time_ms() + duration_ms;
	while (!is_stopped(sim))
	{
		rem = end - get_time_ms();
		if (rem <= 0)
			break ;
		if (rem > 1)
			usleep(500);
		else
			usleep(100);
	}
}

struct timespec	ms_to_abs_timespec(long target_ms)
{
	struct timespec	ts;

	if (target_ms < 0)
		target_ms = 0;
	ts.tv_sec = target_ms / 1000L;
	ts.tv_nsec = (target_ms % 1000L) * 1000000L;
	return (ts);
}
