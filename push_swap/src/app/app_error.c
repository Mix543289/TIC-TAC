/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   app_error.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcharbon <dcharbon@student.42lehavre.fr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 16:27:47 by dcharbon          #+#    #+#             */
/*   Updated: 2026/12/08 16:27:47 by dcharbon         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */



#include "../../include/push_swap.h"

int	app_error(t_app *app)
{
	write(2, "Error\n", 6);
	app_cleanup(app);
	return (1);
}
