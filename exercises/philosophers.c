/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophers.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbalderr <lbalderr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 15:24:08 by lbalderr          #+#    #+#             */
/*   Updated: 2026/11/27 15:39:56 by lbalderr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <pthread.h>
#include <stdio.h>
#include <unistd.h>
#include "structs.h"

void	init_table(t_table *table)
{
	int	i;

	i = 0;
	while (i < N)
	{
		pthread_mutex_init(&table->forks[i], NULL);
		table->philos[i].id = i + 1;
		table->philos[i].left_fork = &table->forks[i];
		table->philos[i].right_fork = &table->forks[(i + 1) % N];
		i++;
	}
}

void	*philosopher(void *arg)
{
	t_philo	*p;

	p = (t_philo *)arg;
	if (p->id == N)
	{
		pthread_mutex_lock(p->right_fork);
		printf("Philosopher %d has taken right fork\n", p->id);
		usleep(1000);
		pthread_mutex_lock(p->left_fork);
		printf("Philosopher %d has taken left fork and is eating\n", p->id);
	}
	else
	{
		pthread_mutex_lock(p->left_fork);
		printf("Philosopher %d has taken left fork\n", p->id);
		usleep(1000);
		pthread_mutex_lock(p->right_fork);
		printf("Philosopher %d has taken right fork and is eating\n", p->id);
	}
	pthread_mutex_unlock(p->right_fork);
	pthread_mutex_unlock(p->left_fork);
	return (NULL);
}

void	cleanup_table(t_table *table)
{
	int	i;

	i = 0;
	while (i < N)
	{
		pthread_mutex_destroy(&table->forks[i]);
		i++;
	}
}

int	main(void)
{
	t_table		table;
	pthread_t	threads[N];
	int			i;

	init_table(&table);
	i = 0;
	while (i < N)
	{
		pthread_create(&threads[i], NULL, philosopher, &table.philos[i]);
		i++;
	}
	i = 0;
	while (i < N)
	{
		pthread_join(threads[i], NULL);
		i++;
	}
	cleanup_table(&table);
	return (0);
}
