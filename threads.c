/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   threads.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbalderr <lbalderr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/21 17:52:51 by lbalderr          #+#    #+#             */
/*   Updated: 2026/11/21 19:49:26 by lbalderr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <pthread.h>
#include <stdio.h>

void	*foo(void *arg)
{
	pthread_t	thread_id;
	int			index;

	index = *(int *)arg;
	thread_id = pthread_self();
	printf("Current thread ID: %lu\n", (unsigned long)thread_id);
	printf("arg passed: %d\n", index);
	return (NULL);
}

int	main(void)
{
	pthread_t	threads[3];
	int*		a[3];
	int			i;

	i = 0;
	while (i < 3)
	{
		a[i] = malloc(sizeof(int));
		*a = i + 1;
		if (pthread_create(&threads[i], NULL, foo, a) != 0)
			return (1);
		i++;
	}
	i = 0;
	while (i < 3)
	{
		if (pthread_join(threads[i], NULL) != 0)
			return (1);
		i++;
	}
	return (0);
}
