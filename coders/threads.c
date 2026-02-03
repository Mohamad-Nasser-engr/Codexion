/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   threads.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monasser <monasser@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/29 10:28:49 by monasser          #+#    #+#             */
/*   Updated: 2026/02/03 12:00:01 by monasser         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	ft_isdigit(char *s)
{
	int	i;

	i = 0;
	while (s[i])
	{
		if (s[i] < '0' || s[i] > '9')
		{
			return (0);
		}
		i++;
	}
	return (1);
}

int	input_validate(char **argv)
{
	int	i;

	i = 1;
	while (argv[i])
	{
		if (ft_isdigit(argv[i]) == 0 && i != 8)
		{
			write(1, "Error: Invalid Arguments\n", 26);
			return (-1);
		}
		i++;
	}
	return (1);
}

void	*is_burn(void *arg)
{
	t_thread_data	*data;
	struct timespec	ts;
	int				res;
	long			target_ms;

	data = (t_thread_data *) arg;
	while (!*(data->burn) && !is_everyone_done(data))
	{
		pthread_mutex_lock(data->burn_mutex);
		target_ms = ((data->last_compile.tv_sec * 1000)
				+ (data->last_compile.tv_usec / 1000) + data->av.t_burn);
		ts.tv_sec = target_ms / 1000;
		ts.tv_nsec = (target_ms % 1000) * 1000000;
		res = pthread_cond_timedwait(data->burn_cond, data->burn_mutex, &ts);
		if (!*(data->burn) && res == ETIMEDOUT && !is_everyone_done(data))
		{
			*(data->burn) = 1;
			printf("%ld %d burned out\n",
				ft_calculate_time(data->start), data->id);
		}
		pthread_mutex_unlock(data->burn_mutex);
	}
	return (NULL);
}

void	*ft_cooldown(void	*arg)
{
	t_thread_data	*data;

	data = (t_thread_data *) arg;
	if (*(data->burn) || is_everyone_done(data))
		return (NULL);
	while (!is_everyone_done(data) && !*(data->burn))
	{
		pthread_mutex_lock(&data->m1->mutex);
		while (data->m1->ready == 1
			&& !is_everyone_done(data) && !*(data->burn))
		{
			pthread_cond_wait(&data->m1->cond, &data->m1->mutex);
		}
		data->m1->ready = 1;
		usleep((data->av.d_cool) * 1000);
		pthread_mutex_unlock(&data->m1->mutex);
		pthread_cond_broadcast(&data->m1->cond);
	}
	return (NULL);
}

void	*thread_func(void *arg)
{
	t_thread_data	*data;
	t_av			av;
	int				is_locked;

	data = (t_thread_data *) arg;
	av = data->av;
	is_locked = 0;
	while (!is_everyone_done(data) && !*(data->burn))
	{
		wait_scheduler(data->args, data);
		ft_thread_lock(data);
		is_locked = 1;
		while (!*(data->burn) && !data->m1->ready && !is_everyone_done(data))
			pthread_cond_wait(&data->m1->cond, &data->m1->mutex);
		while (!*(data->burn) && !data->m2->ready && !is_everyone_done(data))
			pthread_cond_wait(&data->m2->cond, &data->m2->mutex);
		ft_comp(data);
		ft_thread_unlock_broad(data, is_locked);
		is_locked = 0;
		ft_deb_ref(data);
	}
	ft_thread_unlock_broad(data, is_locked);
	pthread_cond_broadcast(data->burn_cond);
	return (NULL);
}
