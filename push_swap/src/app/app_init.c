/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   app_init.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcharbon <dcharbon@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 00:12:48 by dcharbon          #+#    #+#             */
/*   Updated: 2026/11/26 22:33:24 by dcharbon         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

void	app_init(t_app *app)
{
	ft_bzero(app, sizeof(*app));
	app->options.mode = MODE_ADAPTIVE;
	app->options.bench = 0;
}
