/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   main.c                                            :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: username <username@student.42tokyo.jp>    #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/25 23:48:00 by username         #+#    #+#              */
/*   Updated: 2026/12/04 14:28:49 by username        ###   ########.fr        */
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
