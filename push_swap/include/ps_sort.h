/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ps_sort.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcharbon <dcharbon@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 14:38:39 by dcharbon          #+#    #+#             */
/*   Updated: 2026/12/08 14:38:39 by dcharbon         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PS_SORT_H
# define PS_SORT_H

# include "ps_struct.h"

void	dispatcher(t_app *app);
double	compute_disorder(const t_stack *a);
void	push_chunks_a(t_stack *a, t_stack *b, t_stats *stats);
void	sort_simple(t_stack *a, t_stack *b, t_stats *stats);
void	sort_medium(t_stack *a, t_stack *b, t_stats *stats);
void	rotate_max(t_stack *b, t_stats *stats, int pos, int reverse);
void	sort_complex(t_stack *a, t_stack *b, t_stats *stats);
void	sort_three(t_stack *a, t_stats *stats);
void	sort_two(t_stack *a, t_stats *stats);
void	init_stack_b(t_stack *a, t_stack *b, t_stats *stats);
int		find_max_position(t_stack *b);
int		find_target_b(t_stack *b, int rank);
int		find_min_position(t_stack *a);
int		find_target_a(t_stack *a, int rank);
int		get_cost(int pos, int size);
int		get_total_cost(int cost_a, int cost_b);
void	update_best(t_move *best, t_move current, int *best_cost);
t_move	find_best_move(t_stack *a, t_stack *b);
int		get_back_cost(t_stack *a, t_stack *b, t_move *move);
void	execute_move(t_stack *a, t_stack *b,
			t_stats *stats, t_move move);
void	execute_move_back(t_stack *a, t_stack *b,
			t_stats *stats, t_move move);
void	rotate_both_up(t_stack *a, t_stack *b,
			t_stats *stats, t_move *move);
void	rotate_both_down(t_stack *a, t_stack *b,
			t_stats *stats, t_move *move);
void	rotate_a(t_stack *a, t_stats *stats, t_move *move);
void	rotate_b(t_stack *b, t_stats *stats, t_move *move);
void	rotate_min_to_top(t_stack *a, t_stats *stats);

#endif
