/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbalderr <lbalderr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 12:26:49 by lbalderr          #+#    #+#             */
/*   Updated: 2026/12/02 13:40:31 by lbalderr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	init_sim(t_sim *sim, t_config cfg)
{
	memset(sim, 0, sizeof(t_sim));
	sim->cfg = cfg;
	if (init_sync(sim) != 0)
		return (cleanup_sim(sim, -1));
	if (init_dongles(sim) != 0)
		return (cleanup_sim(sim, -1));
	if (init_coders(sim) != 0)
		return (cleanup_sim(sim, -1));
	return (0);
}
