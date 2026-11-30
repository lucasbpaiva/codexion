/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbalderr <lbalderr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 15:17:31 by lbalderr          #+#    #+#             */
/*   Updated: 2026/11/30 15:17:33 by lbalderr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef HEAP_H
# define HEAP_H

# include <stdlib.h>

typedef enum e_sched
{
	SCHED_FIFO,
	SCHED_EDF
}	t_sched;

typedef struct s_heap_node
{
	long	priority_key;
	long	ticket;
	int		coder_id;
}	t_heap_node;

typedef struct s_heap
{
	t_heap_node	*nodes;
	int			size;
	int			capacity;
	t_sched		sched;
}	t_heap;

int		heap_init(t_heap *heap, int capacity, t_sched sched);
int		heap_push(t_heap *heap, t_heap_node node);
int		heap_pop(t_heap *heap, t_heap_node *out);
int		heap_peek(const t_heap *heap, t_heap_node *out);
void	heap_destroy(t_heap *heap);

#endif
