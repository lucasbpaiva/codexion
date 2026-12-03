/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle_pair.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbalderr <lbalderr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 15:40:56 by lbalderr          #+#    #+#             */
/*   Updated: 2026/12/03 14:36:39 by lbalderr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	take_dongles(t_coder *coder)
{
	long	cooldown;

	cooldown = coder->sim->cfg.dongle_cooldown;
	if (dongle_acquire(coder, coder->first_dongle) != 0)
		return (-1);
	if (!coder->second_dongle)
	{
		while (!is_stopped(coder->sim))
			usleep(500);
		dongle_release(coder->first_dongle, cooldown);
		return (-1);
	}
	if (dongle_acquire(coder, coder->second_dongle) != 0)
	{
		dongle_release(coder->first_dongle, cooldown);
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
