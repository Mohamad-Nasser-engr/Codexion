/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scheduler.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monasser <monasser@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/02 18:21:58 by monasser          #+#    #+#             */
/*   Updated: 2026/02/02 18:24:48 by monasser         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

// EDF Logic: Returns 1 if 'me' has the earliest deadline among ALL waiters
static int	is_edf_priority(t_code_data *args, t_thread_data *me)
{
	int		i;
	long	my_deadline;
	long	other_deadline;

	my_deadline = (me->last_compile.tv_sec * 1000)
		+ (me->last_compile.tv_usec / 1000) + me->av.t_burn;
	i = -1;
	while (++i < me->av.num_cod)
	{
		if (i == me->id - 1 || !args->sched.waiting[i])
			continue ;
		other_deadline = ((args->data[i].last_compile.tv_sec * 1000)
				+ (args->data[i].last_compile.tv_usec / 1000)
				+ args->data[i].av.t_burn);
		if (other_deadline < my_deadline)
			return (0);
		if (other_deadline == my_deadline && i < me->id - 1)
			return (0);
	}
	return (1);
}

static int	is_fifo_head(t_code_data *args, int id)
{
	if (args->sched.queue_size > 0 && args->sched.queue[0] == id)
		return (1);
	return (0);
}

static void	enqueue_fifo(t_code_data *args, int id)
{
	args->sched.queue[args->sched.queue_size] = id;
	args->sched.queue_size++;
}

static void	dequeue_fifo(t_code_data *args)
{
	int	i;

	if (args->sched.queue_size == 0)
		return ;
	i = 0;
	while (i < args->sched.queue_size - 1)
	{
		args->sched.queue[i] = args->sched.queue[i + 1];
		i++;
	}
	args->sched.queue_size--;
}

void	wait_scheduler(t_code_data *args, t_thread_data *data)
{
	int	is_fifo;
	int	is_edf;

	if (!data->av.sch)
		return ;
	is_fifo = (strcmp(data->av.sch, "fifo") == 0);
	is_edf = (strcmp(data->av.sch, "edf") == 0);
	if (!is_fifo && !is_edf)
		return ;
	pthread_mutex_lock(&args->sched.mutex);
	if (is_fifo)
		enqueue_fifo(args, data->id - 1);
	args->sched.waiting[data->id - 1] = 1;
	while (1)
	{
		if (is_fifo && is_fifo_head(args, data->id - 1))
			break ;
		if (is_edf && is_edf_priority(args, data))
			break ;
		pthread_cond_wait(&args->sched.cond, &args->sched.mutex);
	}
	args->sched.waiting[data->id - 1] = 0;
	if (is_fifo)
		dequeue_fifo(args);
	ft_help(args);
}
