/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   task.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbalderr <lbalderr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 17:15:52 by lbalderr          #+#    #+#             */
/*   Updated: 2026/11/24 13:58:36 by lbalderr         ###   ########.fr       */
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
