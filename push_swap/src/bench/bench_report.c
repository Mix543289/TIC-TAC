/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench_report.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcharbon <dcharbon@student.42lehavre.fr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 15:16:34 by dcharbon          #+#    #+#             */
/*   Updated: 2026/12/08 15:16:34 by dcharbon         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

static void	bench_print_strategy(t_mode mode)
{
	if (mode == MODE_SIMPLE)
		ft_putstr_fd("Simple / O(n²)", 2);
	else if (mode == MODE_MEDIUM)
		ft_putstr_fd("Medium / O(n√n)", 2);
	else if (mode == MODE_COMPLEX)
		ft_putstr_fd("Complex / O(n log n)", 2);
	else if (mode == MODE_ADAPTIVE)
		ft_putstr_fd("Adaptive", 2);
}

static void	bench_print_disorder(double disorder)
{
	int	disord;
	int	decimal;

	disord = (int)(disorder * 10000 + 0.5);
	decimal = disord % 100;
	ft_putstr_fd("[bench] disorder: ", 2);
	ft_putnbr_fd(disord / 100, 2);
	ft_putchar_fd('.', 2);
	if (decimal < 10)
		ft_putchar_fd('0', 2);
	ft_putnbr_fd(decimal, 2);
	ft_putstr_fd("%\n", 2);
}

static void	bench_print_used_strategy(t_stats *stats, t_mode mode)
{
	ft_putstr_fd("[bench] strategy: ", 2);
	if (mode == MODE_ADAPTIVE)
	{
		ft_putstr_fd("Adaptive -> ", 2);
		bench_print_strategy(stats->used_mode);
	}
	else
		bench_print_strategy(mode);
	ft_putchar_fd('\n', 2);
}

void	bench_report(t_stats *stats, t_mode mode)
{
	if (!stats)
		return ;
	bench_print_disorder(stats->disorder);
	bench_print_used_strategy(stats, mode);
	ft_putstr_fd("[bench] total_ops: ", 2);
	ft_putnbr_fd(stats->total, 2);
	ft_putchar_fd('\n', 2);
	bench_print_operations(stats);
}
