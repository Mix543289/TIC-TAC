/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   choose_strategy.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcharbon <dcharbon@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 15:15:10 by dcharbon          #+#    #+#             */
/*   Updated: 2026/12/08 15:15:10 by dcharbon         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

void	dispatcher(t_app *app)
{
	t_mode	mode;

	mode = app->options.mode;
	if (mode == MODE_ADAPTIVE)
	{
		if (app->initial_size <= 5)
			mode = MODE_COMPLEX;
		else if (app->stats.disorder < 0.2)
			mode = MODE_SIMPLE;
		else if (app->stats.disorder < 0.5)
			mode = MODE_MEDIUM;
		else
			mode = MODE_COMPLEX;
	}
	app->stats.used_mode = mode;
	if (stack_is_sorted(&app->a))
		return ;
	if (mode == MODE_SIMPLE)
		sort_simple(&app->a, &app->b, &app->stats);
	else if (mode == MODE_MEDIUM)
		sort_medium(&app->a, &app->b, &app->stats);
	else if (mode == MODE_COMPLEX)
		sort_complex(&app->a, &app->b, &app->stats);
}
