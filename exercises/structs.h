/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   structs.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbalderr <lbalderr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 17:15:52 by lbalderr          #+#    #+#             */
/*   Updated: 2026/11/27 17:25:18 by lbalderr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef STRUCTS_H

# define STRUCTS_H

typedef struct s_task
{
	int	id;
	int	value;
}	t_task;

typedef struct s_counter
{
	int				count;
	pthread_mutex_t	mutex;
}	t_counter;

# define CAP 4

typedef struct s_queue
{
	int				buf[CAP];
	int				count;
	int				in;
	int				out;
	int				done;
	pthread_mutex_t	mutex;
	pthread_cond_t	can_produce;
	pthread_cond_t	can_consume;
}	t_queue;

typedef struct s_sync
{
	int				ready;
	pthread_mutex_t	mutex;
	pthread_cond_t	cond;
}	t_sync;

typedef struct s_timed
{
	int				ready;
	long			timeout_ms;
	pthread_mutex_t	mutex;
	pthread_cond_t	cond;
}	t_timed;

# define N 5

typedef struct s_philo
{
	int				id;
	pthread_mutex_t	*left_fork;
	pthread_mutex_t	*right_fork;
}	t_philo;

typedef struct s_table
{
	pthread_mutex_t	forks[N];
	t_philo			philos[N];
}	t_table;

typedef struct s_stop
{
	int				flag;
	pthread_mutex_t	mutex;
}	t_stop;

#endif
