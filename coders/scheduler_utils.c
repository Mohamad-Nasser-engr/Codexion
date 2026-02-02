/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scheduler_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monasser <monasser@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/02 18:21:49 by monasser          #+#    #+#             */
/*   Updated: 2026/02/02 18:24:21 by monasser         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	init_scheduler(t_code_data *args, int count)
{
	pthread_mutex_init(&args->sched.mutex, NULL);
	pthread_cond_init(&args->sched.cond, NULL);
	args->sched.queue = malloc(sizeof(int) * count);
	args->sched.waiting = malloc(sizeof(int) * count);
	if (!args->sched.queue || !args->sched.waiting)
		return (-1);
	args->sched.queue_size = 0;
	memset(args->sched.waiting, 0, sizeof(int) * count);
	return (0);
}

void	destroy_scheduler(t_code_data *args)
{
	pthread_mutex_destroy(&args->sched.mutex);
	pthread_cond_destroy(&args->sched.cond);
	if (args->sched.queue)
		free(args->sched.queue);
	if (args->sched.waiting)
		free(args->sched.waiting);
}

void	ft_help(t_code_data *args)
{
	pthread_cond_broadcast(&args->sched.cond);
	pthread_mutex_unlock(&args->sched.mutex);
}
