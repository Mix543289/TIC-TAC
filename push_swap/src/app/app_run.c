/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   app_run.c                                         :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: username <username@student.42tokyo.jp>    #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/12/04 14:29:49 by username         #+#    #+#              */
/*   Updated: 2026/12/04 14:29:50 by username        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

void	app_run(t_app *app)
{
	dispatcher(app);
	if (app->options.bench)
		bench_report(&app->stats, app->options.mode);
}
