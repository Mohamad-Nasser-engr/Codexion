/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monasser <monasser@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/23 11:08:40 by monasser          #+#    #+#             */
/*   Updated: 2026/01/30 12:19:13 by monasser         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	*is_burn(void *arg)
{
	t_thread_data	*data;
	struct timespec	ts;
	int				res;
	long			target_ms;

	data = (t_thread_data *) arg;
	while (!*(data->burn)
		&& !is_everyone_done(data->av.num_cod, data->av.req, data->completed))
	{
		pthread_mutex_lock(data->burn_mutex);
		target_ms = ((data->last_compile.tv_sec * 1000)
				+ (data->last_compile.tv_usec / 1000) + data->av.t_burn);
		ts.tv_sec = target_ms / 1000;
		ts.tv_nsec = (target_ms % 1000) * 1000000;
		res = pthread_cond_timedwait(data->burn_cond, data->burn_mutex, &ts);
		if (!*(data->burn) && res == ETIMEDOUT)
		{
			*(data->burn) = 1;
			printf("%ld %d burned out\n",
				ft_calculate_time(data->start), data->id);
		}
		pthread_mutex_unlock(data->burn_mutex);
	}
	return (NULL);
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
	if (i == 0)
		c_data->data[i].m1 = &c_data->mutexes[av.num_cod - 1];
	else
		c_data->data[i].m1 = &c_data->mutexes[i - 1];
	c_data->data[i].m2 = &c_data->mutexes[i];
}

void	threads_creation(t_code_data *c_data, t_av av)
{
	int				i;
	struct timeval	start;

	i = 0;
	gettimeofday(&start, NULL);
	while (i < av.num_cod)
	{
		ft_set_thread_data(i, c_data, av, start);
		pthread_create(&c_data->threads[i], NULL,
			thread_func, &c_data->data[i]);
		pthread_create(&c_data->countdown_threads[i], NULL,
			ft_cooldown, &c_data->data[i]);
		pthread_create(&c_data->burn_threads[i], NULL,
			is_burn, &c_data->data[i]);
		i++;
	}
}

int	ft_set_data(t_code_data	*c_data, t_av av)
{
	c_data->threads = malloc(sizeof(pthread_t) * av.num_cod);
	c_data->countdown_threads = malloc(sizeof(pthread_t) * av.num_cod);
	c_data->burn_threads = malloc(sizeof(pthread_t) * av.num_cod);
	c_data->mutexes = malloc(sizeof(t_mutex_cooldown) * av.num_cod);
	c_data->data = malloc(sizeof(t_thread_data) * av.num_cod);
	c_data->countdown_cond = malloc(sizeof(pthread_cond_t) * av.num_cod);
	c_data->completed = malloc(sizeof(int) * av.num_cod);
	c_data->burn_mutex = malloc(sizeof(t_mutex_cooldown) * av.num_cod);
	c_data->burn_cond = malloc(sizeof(pthread_cond_t) * av.num_cod);
	if (!c_data->mutexes || !c_data->data || !c_data->burn_threads
		|| !c_data->countdown_cond || !c_data->completed
		|| !c_data->threads || !c_data->countdown_threads
		|| !c_data->burn_mutex || !c_data->burn_cond)
		return (-1);
	memset(c_data->completed, 0, av.num_cod * sizeof(int));
	return (0);
}

void	ft_mutex_cond_setup(t_code_data	*c_data, t_av av)
{
	int	i;

	i = 0;
	while (i < av.num_cod)
	{
		pthread_cond_init(&c_data->countdown_cond[i], NULL);
		pthread_cond_init(&c_data->burn_cond[i], NULL);
		i++;
	}
	i = 0;
	while (i < av.num_cod)
	{
		pthread_mutex_init(&c_data->mutexes[i].mutex, NULL);
		c_data->mutexes[i].ready = 1;
		c_data->mutexes[i].cond = c_data->countdown_cond[i];
		pthread_mutex_init(&c_data->burn_mutex[i], NULL);
		i++;
	}
}

void	ft_threads_join(t_code_data *c_data, t_av av)
{
	int	i;

	i = 0;
	while (i < av.num_cod)
	{
		pthread_join(c_data->threads[i], NULL);
		i++;
	}
	i = 0;
	while (i < av.num_cod)
	{
		pthread_join(c_data->countdown_threads[i], NULL);
		i++;
	}
	while (i < av.num_cod)
	{
		pthread_join(c_data->burn_threads[i], NULL);
		i++;
	}
}

void	ft_setup(t_av av)
{
	int			i;
	t_code_data	c_data;
	int			burn;

	i = ft_set_data(&c_data, av);
	if (i == -1)
		return ;
	burn = 0;
	c_data.burn = &burn;
	ft_mutex_cond_setup(&c_data, av);
	threads_creation(&c_data, av);
	ft_threads_join(&c_data, av);
	return (free(c_data.threads), free(c_data.mutexes),
		free(c_data.data), free(c_data.countdown_cond),
		free(c_data.completed), free(c_data.countdown_threads));
}

int	main(int argc, char **argv)
{
	t_av	av;

	if (argc == 9)
	{
		av = ft_init_av(argv);
		if (av.num_cod <= 1)
		{
			write(1, "Error: Not enough Coders/Dongles", 27);
			return (0);
		}
		ft_setup(av);
	}
	else
		write(1, "Error: Not enough arguments", 27);
	return (0);
}
