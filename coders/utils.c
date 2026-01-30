/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monasser <monasser@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/29 10:28:49 by monasser          #+#    #+#             */
/*   Updated: 2026/01/30 12:40:29 by monasser         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	is_everyone_done(int num_coders, int req, int *completed)
{
	int	i;

	i = 0;
	while (i < num_coders)
	{
		if (completed[i] < req)
			return (0);
		i++;
	}
	return (1);
}

t_av	ft_init_av(char **argv)
{
	t_av	av;

	av.num_cod = atoi(argv[1]);
	av.t_burn = atoi(argv[2]);
	av.t_comp = atoi(argv[3]);
	av.t_debug = atoi(argv[4]);
	av.t_refac = atoi(argv[5]);
	av.req = atoi(argv[6]);
	av.d_cool = atoi(argv[7]);
	av.sch = argv[8];
	return (av);
}

void	*ft_cooldown(void	*arg)
{
	t_thread_data	*data;

	data = (t_thread_data *) arg;
	if (*(data->burn)
		|| is_everyone_done(data->av.num_cod, data->av.req, data->completed))
		return (NULL);
	while (!is_everyone_done(data->av.num_cod, data->av.req, (data->completed))
		&& !*(data->burn))
	{
		pthread_mutex_lock(&data->m1->mutex);
		while (data->m1->ready == 1
			&& !is_everyone_done(data->av.num_cod,
				data->av.req, data->completed) && !*(data->burn))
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

long	ft_calculate_time(struct timeval start)
{
	struct timeval	current_time;
	long			sec;
	long			usec;

	gettimeofday(&current_time, NULL);
	sec = (current_time.tv_sec - start.tv_sec) * 1000;
	usec = (current_time.tv_usec - start.tv_usec) / 1000;
	return (sec + usec);
}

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

void	ft_thread_unlock_broad(t_thread_data *data)
{
	pthread_mutex_unlock(&(data->m1->mutex));
	pthread_mutex_unlock(&(data->m2->mutex));
	pthread_cond_broadcast(&data->m1->cond);
	pthread_cond_broadcast(&data->m2->cond);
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

void	*thread_func(void *arg)
{
	t_thread_data	*data;
	t_av			av;

	data = (t_thread_data *) arg;
	av = data->av;
	while (!is_everyone_done(av.num_cod, av.req, data->completed)
		&& !*(data->burn))
	{
		ft_thread_lock(data);
		while (data->m1->ready == 0 && !is_everyone_done(data->av.num_cod, data->av.req, data->completed) && !*(data->burn))
			pthread_cond_wait(&data->m1->cond, &data->m1->mutex);
		while (data->m2->ready == 0 && !is_everyone_done(data->av.num_cod, data->av.req, data->completed) && !*(data->burn))
			pthread_cond_wait(&data->m2->cond, &data->m2->mutex);
		if (*(data->burn))
			break ;
		printf("%ld %d has taken a dongle\n", ft_calculate_time(data->start), data->id);
		printf("%ld %d has taken a dongle\n", ft_calculate_time(data->start), data->id);
		pthread_mutex_lock(data->burn_mutex);
		gettimeofday(&data->last_compile, NULL);
		pthread_mutex_unlock(data->burn_mutex);
		pthread_cond_broadcast(data->burn_cond);
		if (*(data->burn))
			break ;
		printf("%ld %d is compiling\n", ft_calculate_time(data->start), data->id);
		usleep(av.t_comp * 1000);
		data->m1->ready = 0;
		data->m2->ready = 0;
		(data->completed)[data->id - 1]++;
		ft_thread_unlock_broad(data);
		ft_deb_ref(data);
		// if (*(data->burn))
		// 	break ;
		// printf("%ld %d is debugging\n", ft_calculate_time(data->start), data->id);
		// usleep(av.t_debug * 1000);
		// if (*(data->burn))
		// 	break ;
		// printf("%ld %d  is refactoring\n", ft_calculate_time(data->start), data->id);
		// usleep(av.t_refac * 1000);
	}
	ft_thread_unlock_broad(data);
	return (NULL);
}
