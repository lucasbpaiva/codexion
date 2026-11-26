/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lost_wakeup.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbalderr <lbalderr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 16:21:13 by lbalderr          #+#    #+#             */
/*   Updated: 2026/11/26 16:30:51 by lbalderr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <pthread.h>
#include <stdio.h>
#include <unistd.h>
#include "structs.h"

void	*waiter(void *arg)
{
	t_sync	*data;

	data = (t_sync *)arg;
	usleep(50000);
	pthread_mutex_lock(&data->mutex);
	printf("[WAITER]   Acquired lock, about to wait...\n");
	while (!data->ready)
		pthread_cond_wait(&data->cond, &data->mutex);
	printf("[WAITER]   Woke up! ready = %d\n", data->ready);
	pthread_mutex_unlock(&data->mutex);
	return (NULL);
}

void	*signaler(void *arg)
{
	t_sync	*data;

	data = (t_sync *)arg;
	pthread_mutex_lock(&data->mutex);
	data->ready = 1;
	printf("[SIGNALER] Set ready = 1 and sending signal\n");
	pthread_cond_signal(&data->cond);
	pthread_mutex_unlock(&data->mutex);
	return (NULL);
}

int	main(void)
{
	t_sync		data;
	pthread_t	t_wait;
	pthread_t	t_sig;

	data.ready = 0;
	pthread_mutex_init(&data.mutex, NULL);
	pthread_cond_init(&data.cond, NULL);
	pthread_create(&t_wait, NULL, waiter, &data);
	pthread_create(&t_sig, NULL, signaler, &data);
	pthread_join(t_wait, NULL);
	pthread_join(t_sig, NULL);
	pthread_cond_destroy(&data.cond);
	pthread_mutex_destroy(&data.mutex);
	return (0);
}
