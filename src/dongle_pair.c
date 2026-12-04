/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle_pair.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbalderr <lbalderr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 15:40:56 by lbalderr          #+#    #+#             */
/*   Updated: 2026/12/04 15:57:50 by lbalderr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	reserve_pair(t_coder *coder)
{
	int	err;

	pthread_mutex_lock(&coder->first_dongle->mutex);
	pthread_mutex_lock(&coder->second_dongle->mutex);
	err = is_stopped(coder->sim);
	if (!err)
		err = dongle_enqueue(coder, coder->first_dongle);
	if (!err)
		err = dongle_enqueue(coder, coder->second_dongle);
	pthread_mutex_unlock(&coder->second_dongle->mutex);
	pthread_mutex_unlock(&coder->first_dongle->mutex);
	return (err);
}

int	take_dongles(t_coder *coder)
{
	if (reserve_pair(coder) != 0)
		return (-1);
	if (dongle_acquire(coder, coder->first_dongle) != 0)
		return (-1);
	if (dongle_acquire(coder, coder->second_dongle) != 0)
	{
		dongle_release(coder->first_dongle, coder->sim->cfg.dongle_cooldown);
		return (-1);
	}
	return (0);
}

void	release_dongles(t_coder *coder)
{
	long	cooldown;

	cooldown = coder->sim->cfg.dongle_cooldown;
	dongle_release(coder->second_dongle, cooldown);
	dongle_release(coder->first_dongle, cooldown);
}
