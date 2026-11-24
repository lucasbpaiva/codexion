/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   task.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbalderr <lbalderr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 17:15:52 by lbalderr          #+#    #+#             */
/*   Updated: 2026/11/24 18:38:01 by lbalderr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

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

#define CAP 4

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
