/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   drift_lab.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbalderr <lbalderr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 15:58:44 by lbalderr          #+#    #+#             */
/*   Updated: 2026/11/30 15:58:45 by lbalderr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <pthread.h>
#include <stdio.h>
#include <sys/time.h>
#include <unistd.h>
#include "structs.h"

long	get_time_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000L + tv.tv_usec / 1000L);
}

int	is_stopped(t_stop *stop)
{
	int	val;

	pthread_mutex_lock(&stop->mutex);
	val = stop->flag;
	pthread_mutex_unlock(&stop->mutex);
	return (val);
}

void	precise_sleep(long ms, t_stop *stop)
{
	long	start;

	start = get_time_ms();
	while ((get_time_ms() - start) < ms)
	{
		if (stop && is_stopped(stop))
			break ;
		usleep(500);
	}
}

void	run_benchmark(t_stop *stop)
{
	long	start;
	long	elapsed;
	int		i;

	start = get_time_ms();
	i = 0;
	while (i++ < 100)
		usleep(100000);
	elapsed = get_time_ms() - start;
	printf("Naive usleep(100000) x 100: %ld ms (drift: +%ld ms)\n",
		elapsed, elapsed - 10000L);
	start = get_time_ms();
	i = 0;
	while (i++ < 100)
		precise_sleep(100, stop);
	elapsed = get_time_ms() - start;
	printf("precise_sleep(100)   x 100: %ld ms (drift: +%ld ms)\n",
		elapsed, elapsed - 10000L);
}

int	main(void)
{
	t_stop	stop;

	stop.flag = 0;
	pthread_mutex_init(&stop.mutex, NULL);
	run_benchmark(&stop);
	pthread_mutex_destroy(&stop.mutex);
	return (0);
}
