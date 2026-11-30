/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap_sift.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbalderr <lbalderr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 16:55:27 by lbalderr          #+#    #+#             */
/*   Updated: 2026/11/30 19:28:09 by lbalderr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "heap.h"

void	heap_swap(t_heap_node *a, t_heap_node *b)
{
	t_heap_node	tmp;

	tmp = *a;
	*a = *b;
	*b = tmp;
}

void	sift_up(t_heap *heap, int idx)
{
	int	parent;

	while (idx > 0)
	{
		parent = (idx - 1) / 2;
		if (!heap_less(heap, idx, parent))
			break ;
		heap_swap(&heap->nodes[idx], &heap->nodes[parent]);
		idx = parent;
	}
}

static int	min_child(const t_heap *heap, int idx)
{
	int	left;
	int	right;

	left = (2 * idx) + 1;
	right = left + 1;
	if (right < heap->size && heap_less(heap, right, left))
		return (right);
	return (left);
}

void	sift_down(t_heap *heap, int idx)
{
	int	child;

	while ((2 * idx) + 1 < heap->size)
	{
		child = min_child(heap, idx);
		if (!heap_less(heap, child, idx))
			break ;
		heap_swap(&heap->nodes[child], &heap->nodes[idx]);
		idx = child;
	}
}
