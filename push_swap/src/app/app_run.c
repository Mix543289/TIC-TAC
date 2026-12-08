/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   app_run.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcharbon <dcharbon@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 15:16:07 by dcharbon          #+#    #+#             */
/*   Updated: 2026/12/08 15:16:07 by dcharbon         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

void	app_run(t_app *app)
{
	dispatcher(app);
	if (app->options.bench)
		bench_report(&app->stats, app->options.mode);
}
