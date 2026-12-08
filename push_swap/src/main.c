/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lragot <lragot@student.42lehavre.fr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 14:37:44 by lragot            #+#    #+#             */
/*   Updated: 2026/12/08 14:37:44 by lragot           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/push_swap.h"

int	main(int argc, char **argv)
{
	t_app	app;

	app_init(&app);
	if (!parse_arguments(&app, argc, argv))
		return (app_error(&app));
	if (!app_prepare(&app))
		return (app_error(&app));
	app_run(&app);
	app_cleanup(&app);
	return (0);
}
