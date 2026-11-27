/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   timed_wait.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbalderr <lbalderr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 17:12:54 by lbalderr          #+#    #+#             */
/*   Updated: 2026/11/26 17:16:29 by lbalderr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <errno.h>
#include <pthread.h>
#include <stdio.h>
#include <sys/time.h>
#include <unistd.h>
#include "structs.h"

/* return current time in miliseconds */
long	now_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000L + tv.tv_usec / 1000L);
}

struct timespec	make_deadline(long ms)
{
	struct timeval	tv;
	struct timespec	ts;

	gettimeofday(&tv, NULL);
	ts.tv_sec = tv.tv_sec + (ms / 1000L);
	ts.tv_nsec = (tv.tv_usec * 1000L) + ((ms % 1000L) * 1000000L);
	if (ts.tv_nsec >= 1000000000L)
	{
		ts.tv_sec += ts.tv_nsec / 1000000000L;
		ts.tv_nsec %= 1000000000L;
	}
	return (ts);
}

void	*waiter(void *arg)
{
	t_timed			*data;
	struct timespec	deadline;
	long			start;
	int				rc;

	data = (t_timed *)arg;
	start = now_ms();
	deadline = make_deadline(data->timeout_ms);
	rc = 0;
	pthread_mutex_lock(&data->mutex);
	while (!data->ready && rc != ETIMEDOUT)
		rc = pthread_cond_timedwait(&data->cond, &data->mutex, &deadline);
	if (rc == ETIMEDOUT)
		printf("[TIMEOUT] Timed out after %ld ms\n", now_ms() - start);
	else
		printf("[EARLY]   Woken early at %ld ms (limit %ld ms)\n",
			now_ms() - start, data->timeout_ms);
	pthread_mutex_unlock(&data->mutex);
	return (NULL);
}

void	run_case(t_timed *data, long timeout_ms, long signal_after_ms)
{
	pthread_t	thread;

	data->ready = 0;
	data->timeout_ms = timeout_ms;
	pthread_create(&thread, NULL, waiter, data);
	if (signal_after_ms >= 0)
	{
		usleep(signal_after_ms * 1000L);
		pthread_mutex_lock(&data->mutex);
		data->ready = 1;
		pthread_cond_signal(&data->cond);
		pthread_mutex_unlock(&data->mutex);
	}
	pthread_join(thread, NULL);
}

int	main(void)
{
	t_timed	data;

	pthread_mutex_init(&data.mutex, NULL);
	pthread_cond_init(&data.cond, NULL);
	run_case(&data, 200, -1);
	run_case(&data, 1000, 150);
	pthread_cond_destroy(&data.cond);
	pthread_mutex_destroy(&data.mutex);
	return (0);
}
