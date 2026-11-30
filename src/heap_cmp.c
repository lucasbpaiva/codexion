/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap_cmp.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbalderr <lbalderr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 17:03:20 by lbalderr          #+#    #+#             */
/*   Updated: 2026/11/30 19:49:00 by lbalderr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "heap.h"

static int	tie_break(t_heap_node a, t_heap_node b)
{
	if (a.ticket != b.ticket)
		return (a.ticket < b.ticket);
	return (a.coder_id < b.coder_id);
}

int	heap_less(const t_heap *heap, int i, int j)
{
	t_heap_node	a;
	t_heap_node	b;

	a = heap->nodes[i];
	b = heap->nodes[j];
	if (a.priority_key != b.priority_key)
		return (a.priority_key < b.priority_key);
	return (tie_break(a, b));
}
