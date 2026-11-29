/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   app_prepare.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcharbon <dcharbon@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 22:32:53 by dcharbon          #+#    #+#             */
/*   Updated: 2026/11/29 22:32:53 by dcharbon         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

int	app_prepare(t_app *app)
{
	if (!app)
		return (0);
	app->initial_size = app->a.size;
	if (app->initial_size <= 1)
	{
		app->stats.disorder = 0.0;
		return (1);
	}
	app->stats.disorder = compute_disorder(app->a);
	if (!rank_normalize(&app->a))
		return (0);
	return (1);
}
// preparation pour le tri. si taille de stack a <= 1, disorder = 0.0 et return 1. sinon, calcul de disorder et normalisation des rangs.
