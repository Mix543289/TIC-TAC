/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench_operations.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcharbon <dcharbon@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 15:16:27 by dcharbon          #+#    #+#             */
/*   Updated: 2026/12/08 15:16:27 by dcharbon         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

static void	bench_init_names(char **ops)
{
	ops[0] = "sa";
	ops[1] = "sb";
	ops[2] = "ss";
	ops[3] = "pa";
	ops[4] = "pb";
	ops[5] = "ra";
	ops[6] = "rb";
	ops[7] = "rr";
	ops[8] = "rra";
	ops[9] = "rrb";
	ops[10] = "rrr";
}

void	bench_print_operations(t_stats *stats)
{
	int		i;
	char	*ops[11];

	bench_init_names(ops);
	i = 0;
	ft_putstr_fd("[bench] ", 2);
	while (i < 11)
	{
		if (i == 5)
		{
			ft_putchar_fd('\n', 2);
			ft_putstr_fd("[bench] ", 2);
		}
		ft_putstr_fd(ops[i], 2);
		ft_putstr_fd(": ", 2);
		ft_putnbr_fd(stats->counts[i], 2);
		ft_putstr_fd("  ", 2);
		i++;
	}
	ft_putchar_fd('\n', 2);
}
