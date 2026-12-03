/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   app_finish.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcharbon <dcharbon@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 22:18:52 by dcharbon          #+#    #+#             */
/*   Updated: 2026/11/29 22:18:52 by dcharbon         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

void	app_cleanup(t_app *app)
{
	stack_clear(&app->a);
	stack_clear(&app->b);
}

// free les ressources des stacks a et b.