/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   threads_ex1.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbalderr <lbalderr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/21 17:52:51 by lbalderr          #+#    #+#             */
/*   Updated: 2026/11/23 15:57:39 by lbalderr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

void	*foo(void *arg)
{
	int			index;
	int			*result;

	index = *(int *)arg;
	result = malloc(sizeof(int));
	if (!result)
		return (NULL);
	*result = index + 1;
	printf("dev #%d is working\n", index);
	return ((void *)result);
}

int	join_threads(pthread_t *threads, int **args, int count)
{
	int	i;
	int	*res;

	i = 0;
	while (i < count)
	{
		if (pthread_join(threads[i], (void **)&res) != 0)
			return (1);
		if (res)
		{
			printf("Thread returned: %d\n", *res);
			free(res);
		}
		free(args[i]);
		i++;
	}
	return (0);
}

int	main(void)
{
	pthread_t	threads[3];
	int			*a[3];
	int			i;

	i = 0;
	while (i < 3)
	{
		a[i] = malloc(sizeof(int));
		if (!a[i])
		{
			join_threads(threads, a, i);
			return (1);
		}
		*a[i] = i;
		if (pthread_create(&threads[i], NULL, foo, (void *)a[i]) != 0)
		{
			free(a[i]);
			join_threads(threads, a, i);
			return (1);
		}
		i++;
	}
	return (join_threads(threads, a, 3));
}
