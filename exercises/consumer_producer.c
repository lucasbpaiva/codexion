/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   consumer_producer.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbalderr <lbalderr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 18:38:55 by lbalderr          #+#    #+#             */
/*   Updated: 2026/11/24 18:38:56 by lbalderr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <pthread.h>
#include <stdio.h>
#include <unistd.h>
#include "structs.h"

void	*producer(void *arg)
{
	t_queue	*q;
	int		i;

	q = (t_queue *)arg;
	i = 0;
	while (i < 10)
	{
		pthread_mutex_lock(&q->mutex);
		while (q->count == CAP)
			pthread_cond_wait(&q->can_produce, &q->mutex);
		q->buf[q->in] = i * 10;
		q->in = (q->in + 1) % CAP;
		q->count++;
		printf("[PROD] Pushed %d (count=%d)\n", i * 10, q->count);
		pthread_cond_signal(&q->can_consume);
		pthread_mutex_unlock(&q->mutex);
		usleep(20000);
		i++;
	}
	pthread_mutex_lock(&q->mutex);
	q->done = 1;
	pthread_cond_broadcast(&q->can_consume);
	pthread_mutex_unlock(&q->mutex);
	return (NULL);
}

void	*consumer(void *arg)
{
	t_queue	*q;
	int		item;

	q = (t_queue *)arg;
	while (1)
	{
		pthread_mutex_lock(&q->mutex);
		while (q->count == 0 && !q->done)
			pthread_cond_wait(&q->can_consume, &q->mutex);
		if (q->count == 0 && q->done)
		{
			pthread_mutex_unlock(&q->mutex);
			break ;
		}
		item = q->buf[q->out];
		q->out = (q->out + 1) % CAP;
		q->count--;
		pthread_cond_signal(&q->can_produce);
		pthread_mutex_unlock(&q->mutex);
		printf("  [CONS] Popped %d\n", item);
		usleep(50000);
	}
	return (NULL);
}

int	main(void)
{
	t_queue		q;
	pthread_t	prod;
	pthread_t	cons[2];

	q.count = 0;
	q.in = 0;
	q.out = 0;
	q.done = 0;
	pthread_mutex_init(&q.mutex, NULL);
	pthread_cond_init(&q.can_produce, NULL);
	pthread_cond_init(&q.can_consume, NULL);
	pthread_create(&prod, NULL, producer, &q);
	pthread_create(&cons[0], NULL, consumer, &q);
	pthread_create(&cons[1], NULL, consumer, &q);
	pthread_join(prod, NULL);
	pthread_join(cons[0], NULL);
	pthread_join(cons[1], NULL);
	pthread_cond_destroy(&q.can_produce);
	pthread_cond_destroy(&q.can_consume);
	pthread_mutex_destroy(&q.mutex);
	return (0);
}
