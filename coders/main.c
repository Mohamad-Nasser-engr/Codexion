/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monasser <monasser@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/23 11:08:40 by monasser          #+#    #+#             */
/*   Updated: 2026/01/29 11:05:09 by monasser         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

pthread_t	*cooldown_threads_creation(t_thread_data	*data, int *completed,
								t_mutex_cooldown *mutexes, t_av av)
{
	int				i;
	pthread_t		*threads;
	struct timeval	start;

	i = 0;
	gettimeofday(&start, NULL);
	threads = malloc(sizeof(pthread_t) * av.num_cod);
	while (i < av.num_cod)
	{
		data[i].id = i + 1;
		data[i].av = av;
		data[i].start = start;
		data[i].completed = completed;
		if (i == 0)
			data[i].m1 = &mutexes[av.num_cod - 1];
		else
			data[i].m1 = &mutexes[i - 1];
		if (i == 0)
			data[i].m2 = &mutexes[0];
		else
			data[i].m2 = &mutexes[i];
		pthread_create(&threads[i], NULL, ft_cooldown, &data[i]);
		i++;
	}
	return (threads);
}

pthread_t	*threads_creation(t_thread_data	*data, int *completed,
								t_mutex_cooldown *mutexes, t_av av)
{
	int				i;
	pthread_t		*threads;
	struct timeval	start;

	i = 0;
	gettimeofday(&start, NULL);
	threads = malloc(sizeof(pthread_t) * av.num_cod);
	while (i < av.num_cod)
	{
		data[i].id = i + 1;
		data[i].av = av;
		data[i].start = start;
		data[i].completed = completed;
		if (i == 0)
			data[i].m1 = &mutexes[av.num_cod - 1];
		else
			data[i].m1 = &mutexes[i - 1];
		if (i == 0)
			data[i].m2 = &mutexes[0];
		else
			data[i].m2 = &mutexes[i];
		pthread_create(&threads[i], NULL, thread_func, &data[i]);
		i++;
	}
	return (threads);
}

int	ft_set_data(t_code_data	*c_data, t_av av)
{
	c_data->mutexes = malloc(sizeof(t_mutex_cooldown) * av.num_cod);
	c_data->data = malloc(sizeof(t_thread_data) * av.num_cod);
	c_data->countdown_cond = malloc(sizeof(pthread_cond_t) * av.num_cod);
	c_data->completed = malloc(sizeof(int) * av.num_cod);
	if (!c_data->mutexes || !c_data->data
		|| !c_data->countdown_cond || !c_data->completed)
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
		i++;
	}
	i = 0;
	while (i < av.num_cod)
	{
		pthread_mutex_init(&c_data->mutexes[i].mutex, NULL);
		c_data->mutexes[i].ready = 1;
		c_data->mutexes[i].cond = c_data->countdown_cond[i];
		i++;
	}
}

void	ft_setup(t_av av)
{
	int			i;
	t_code_data	c_data;

	i = ft_set_data(&c_data, av);
	if (i == -1)
		return ;
	ft_mutex_cond_setup(&c_data, av);
	c_data.threads = threads_creation(c_data.data, c_data.completed, c_data.mutexes, av);
	c_data.countdown_threads = cooldown_threads_creation(c_data.data, c_data.completed, c_data.mutexes, av);
	i = 0;
	while (i < av.num_cod)
	{
		pthread_join(c_data.threads[i], NULL);
		i++;
	}
	i = 0;
	while (i < av.num_cod)
	{
		pthread_join(c_data.countdown_threads[i], NULL);
		i++;
	}
	return (free(c_data.threads), free(c_data.mutexes), free(c_data.data), free(c_data.countdown_cond), free(c_data.completed), free(c_data.countdown_threads));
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
