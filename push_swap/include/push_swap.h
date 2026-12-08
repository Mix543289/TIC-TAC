/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcharbon <dcharbon@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 14:41:28 by dcharbon          #+#    #+#             */
/*   Updated: 2026/12/08 14:41:28 by dcharbon         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include "../libft/libft.h"
# include "ps_struct.h"
# include "ps_sort.h"
# include "ps_ops.h"

void		bench_add(t_stats *stats, int operation);

int			parse_arguments(t_app *app, int argc, char **argv);
int			parse_options(t_app *app, int argc, char **argv);
t_flag		parse_flag_type(const char *arg);
int			parse_scan_arg(t_app *app, const char *arg);
int			parse_token_to_stack(t_app *app,
				const char *start, size_t len);
int			parse_int(const char *str, size_t len, int *out);
int			parse_search_multiple(const t_stack *stack, int value);
int			stack_append_value(t_stack *stack, int value);
void		app_init(t_app *app);
void		stack_clear(t_stack *stack);
void		app_cleanup(t_app *app);
int			app_error(t_app *app);
int			app_prepare(t_app *app);
int			rank_normalize(t_stack *stack);
void		bench_init(t_stats *stats);
void		bench_report(t_stats *stats, t_mode mode);
void		bench_print_operations(t_stats *stats);
void		app_run(t_app *app);
int			stack_is_sorted(const t_stack *stack);
#endif
