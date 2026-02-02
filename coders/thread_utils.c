/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   thread_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monasser <monasser@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/30 13:27:57 by monasser          #+#    #+#             */
/*   Updated: 2026/02/02 17:39:07 by monasser         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	ft_thread_lock(t_thread_data *data)
{
	if (data->id == 1)
	{
		pthread_mutex_lock(&(data->m1->mutex));
		pthread_mutex_lock(&(data->m2->mutex));
	}
	else
	{
		pthread_mutex_lock(&(data->m2->mutex));
		pthread_mutex_lock(&(data->m1->mutex));
	}
}

void	ft_thread_unlock_broad(t_thread_data *data, int is_locked)
{
	if (is_locked)
	{
		pthread_mutex_unlock(&(data->m1->mutex));
		pthread_mutex_unlock(&(data->m2->mutex));
	}
	pthread_cond_broadcast(&data->m1->cond);
	pthread_cond_broadcast(&data->m2->cond);
}

void	ft_comp(t_thread_data *data)
{
	if (*(data->burn))
		return ;
	printf("%ld %d has taken a dongle\n",
		ft_calculate_time(data->start), data->id);
	printf("%ld %d has taken a dongle\n",
		ft_calculate_time(data->start), data->id);
	pthread_mutex_lock(data->burn_mutex);
	gettimeofday(&data->last_compile, NULL);
	pthread_mutex_unlock(data->burn_mutex);
	pthread_cond_broadcast(data->burn_cond);
	if (*(data->burn))
		return ;
	printf("%ld %d is compiling\n", ft_calculate_time(data->start), data->id);
	usleep(data->av.t_comp * 1000);
	data->m1->ready = 0;
	data->m2->ready = 0;
	(data->completed)[data->id - 1]++;
}

void	ft_deb_ref(t_thread_data *data)
{
	if (*(data->burn))
		return ;
	printf("%ld %d is debugging\n", ft_calculate_time(data->start), data->id);
	usleep(data->av.t_debug * 1000);
	if (*(data->burn))
		return ;
	printf("%ld %d  is refactoring\n", ft_calculate_time(data->start), data->id);
	usleep(data->av.t_refac * 1000);
}

void	ft_set_thread_data(int i, t_code_data *c_data,
	t_av av, struct timeval start)
{
	c_data->data[i].id = i + 1;
	c_data->data[i].av = av;
	c_data->data[i].start = start;
	c_data->data[i].last_compile = start;
	c_data->data[i].completed = c_data->completed;
	c_data->data[i].burn = c_data->burn;
	c_data->data[i].burn_mutex = &c_data->burn_mutex[i];
	c_data->data[i].burn_cond = &c_data->burn_cond[i];
	c_data->data[i].args = c_data;
	if (i == 0)
		c_data->data[i].m1 = &c_data->mutexes[av.num_cod - 1];
	else
		c_data->data[i].m1 = &c_data->mutexes[i - 1];
	c_data->data[i].m2 = &c_data->mutexes[i];
}
