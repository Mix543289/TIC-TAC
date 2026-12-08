/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   app_cleanup.c                                     :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: username <username@student.42tokyo.jp>    #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/29 22:18:52 by username         #+#    #+#              */
/*   Updated: 2026/12/04 14:29:22 by username        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

void	app_cleanup(t_app *app)
{
	stack_clear(&app->a);
	stack_clear(&app->b);
}
