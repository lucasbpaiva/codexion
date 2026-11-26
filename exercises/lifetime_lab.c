/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lifetime_lab.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbalderr <lbalderr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 17:07:54 by lbalderr          #+#    #+#             */
/*   Updated: 2026/11/24 18:39:11 by lbalderr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "structs.h"

void	*heap_worker(void *arg)
{
	t_task	*task;

	task = (t_task *)arg;
	usleep(50000);
	printf("[HEAP]  Thread %d | value = %d | addr = %p\n",
		task->id, task->value, (void *)task);
	free(task);
	return (NULL);
}

void	*stack_worker(void *arg)
{
	int	*ptr;

	ptr = (int *)arg;
	usleep(50000);
	printf("[STACK] Read value = %d | addr = %p\n", *ptr, (void *)ptr);
	return (NULL);
}

void	spawn_dangling_threads(pthread_t *threads)
{
	int	local_var;
	int	i;

	i = 0;
	while (i < 3)
	{
		local_var = i * 10;
		pthread_create(&threads[i], NULL, stack_worker, &local_var);
		i++;
	}
}

void	clobber_stack(void)
{
	int	poison[32];
	int	i;

	i = 0;
	while (i < 32)
	{
		poison[i] = 999;
		i++;
	}
	(void)poison;
}

int	main(void)
{
	pthread_t	threads[3];
	t_task		*task;
	int			i;

	i = 0;
	while (i < 3)
	{
		task = malloc(sizeof(t_task));
		if (!task)
			return (1);
		task->id = i;
		task->value = i * 10;
		pthread_create(&threads[i], NULL, heap_worker, task);
		i++;
	}
	i = 0;
	while (i < 3)
		pthread_join(threads[i++], NULL);
	spawn_dangling_threads(threads);
	clobber_stack();
	i = 0;
	while (i < 3)
		pthread_join(threads[i++], NULL);
	return (0);
}
