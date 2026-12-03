/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbalderr <lbalderr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 15:36:35 by lbalderr          #+#    #+#             */
/*   Updated: 2026/12/02 15:38:45 by lbalderr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	dongle_acquire(t_coder *coder, t_dongle *dongle)
{
	pthread_mutex_lock(&dongle->mutex);
	if (is_stopped(coder->sim))
	{
		pthread_mutex_unlock(&dongle->mutex);
		return (-1);
	}
	dongle->holder = coder->id;
	log_status(coder->sim, coder->id, LOG_TAKE);
	return (0);
}

void	dongle_release(t_dongle *dongle)
{
	if (!dongle)
		return ;
	dongle->holder = -1;
	pthread_mutex_unlock(&dongle->mutex);
}
