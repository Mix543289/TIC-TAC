/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   parse_build_a.c                                   :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: username <username@student.42tokyo.jp>    #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/27 00:13:49 by username         #+#    #+#              */
/*   Updated: 2026/12/04 14:30:19 by username        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

int	parse_token_to_stack(t_app *app, const char *start, size_t len)
{
	int	value;

	if (!parse_int(start, len, &value))
		return (0);
	if (parse_search_multiple(&app->a, value))
		return (0);
	if (!stack_append_value(&app->a, value))
		return (0);
	return (1);
}
