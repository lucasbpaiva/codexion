/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbalderr <lbalderr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 16:06:05 by lbalderr          #+#    #+#             */
/*   Updated: 2026/11/30 18:56:43 by lbalderr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "heap.h"

int	heap_init(t_heap *heap, int capacity, t_sched sched)
{
	if (!heap || capacity <= 0)
		return (-1);
	heap->nodes = NULL;
	heap->size = 0;
	heap->capacity = 0;
	heap->sched = sched;
	heap->nodes = malloc((size_t)capacity * sizeof(t_heap_node));
	if (!heap->nodes)
		return (-1);
	heap->capacity = capacity;
	return (0);
}

int	heap_push(t_heap *heap, t_heap_node node)
{
	if (!heap || !heap->nodes || heap->size >= heap->capacity)
		return (-1);
	heap->nodes[heap->size] = node;
	heap->size++;
	sift_up(heap, heap->size - 1);
	return (0);
}

int	heap_pop(t_heap *heap, t_heap_node *out)
{
	if (!heap || !heap->nodes || heap->size <= 0)
		return (-1);
	if (out)
		*out = heap->nodes[0];
	heap->size--;
	if (heap->size > 0)
	{
		heap->nodes[0] = heap->nodes[heap->size];
		sift_down(heap, 0);
	}
	return (0);
}

int	heap_peek(const t_heap *heap, t_heap_node *out)
{
	if (!heap || !heap->nodes || heap->size <= 0)
		return (-1);
	if (out)
		*out = heap->nodes[0];
	return (0);
}

void	heap_destroy(t_heap *heap)
{
	if (!heap)
		return ;
	free(heap->nodes);
	heap->nodes = NULL;
	heap->size = 0;
	heap->capacity = 0;
}
