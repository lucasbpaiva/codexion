/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder_state.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbalderr <lbalderr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 16:53:23 by lbalderr          #+#    #+#             */
/*   Updated: 2026/12/03 15:06:36 by lbalderr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/* updates last_compile_start and increments the compile count */
void	start_compile(t_coder *coder)
{
	pthread_mutex_lock(&coder->state_mutex);
	coder->last_compile_start = get_time_ms();
	coder->compile_count++;
	pthread_mutex_unlock(&coder->state_mutex);
}

long	get_deadline(t_coder *coder)
{
	long	deadline;

	pthread_mutex_lock(&coder->state_mutex);
	deadline = coder->last_compile_start + coder->sim->cfg.time_to_burnout;
	pthread_mutex_unlock(&coder->state_mutex);
	return (deadline);
}

int	get_compile_count(t_coder *coder)
{
	int	count;

	pthread_mutex_lock(&coder->state_mutex);
	count = coder->compile_count;
	pthread_mutex_unlock(&coder->state_mutex);
	return (count);
}

int	all_coders_done(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->cfg.num_coders)
	{
		if (get_compile_count(&sim->coders[i]) < sim->cfg.required_compiles)
			return (0);
		i++;
	}
	return (1);
}
