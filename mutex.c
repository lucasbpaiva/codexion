/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mutex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbalderr <lbalderr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 11:25:46 by lbalderr          #+#    #+#             */
/*   Updated: 2026/11/24 18:39:32 by lbalderr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <pthread.h>
#include <stdio.h>
#include "structs.h"

void	*routine(void *arg)
{
	t_counter	*data;
	int			i;

	data = (t_counter *)arg;
	i = 0;
	while (i < 1000000)
	{
		pthread_mutex_lock(&data->mutex);
		data->count++;
		pthread_mutex_unlock(&data->mutex);
		i++;
	}
	return (NULL);
}

int	join_threads(pthread_t *threads, int index)
{
	int	i;
	int	status;

	status = 0;
	i = 0;
	while (i < index)
	{
		if (pthread_join(threads[i], NULL) != 0)
			status = 1;
		i++;
	}
	return (status);
}

int	main(void)
{
	pthread_t	threads[2];
	t_counter	data;
	int			i;

	data.count = 0;
	if (pthread_mutex_init(&data.mutex, NULL) != 0)
		return (1);
	i = 0;
	while (i < 2)
	{
		if (pthread_create(&threads[i], NULL, routine, &data) != 0)
		{
			join_threads(threads, i);
			pthread_mutex_destroy(&data.mutex);
			return (1);
		}
		i++;
	}
	i = join_threads(threads, 2);
	printf("Total count: %d\n", data.count);
	pthread_mutex_destroy(&data.mutex);
	return (i);
}
