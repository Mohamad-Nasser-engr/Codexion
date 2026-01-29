/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monasser <monasser@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/23 11:08:40 by monasser          #+#    #+#             */
/*   Updated: 2026/01/29 10:29:57 by monasser         ###   ########.fr       */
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

void	ft_setup(t_av av)
{
	pthread_t			*threads;
	pthread_t			*countdown_threads;
	t_mutex_cooldown	*mutexes;
	t_thread_data		*data;
	int					i;
	pthread_cond_t		*countdown_cond;
	int					*completed;

	mutexes = malloc(sizeof(t_mutex_cooldown) * av.num_cod);
	data = malloc(sizeof(t_thread_data) * av.num_cod);
	countdown_cond = malloc(sizeof(pthread_cond_t) * av.num_cod);
	completed = malloc(sizeof(int) * av.num_cod);
	memset(completed, 0, av.num_cod * sizeof(int));
	if (!mutexes || !data || !countdown_cond || !completed)
		return ;
	memset(completed, 0, av.num_cod);
	i = 0;
	while (i < av.num_cod)
	{
		pthread_cond_init(&countdown_cond[i], NULL);
		i++;
	}
	i = 0;
	while (i < av.num_cod)
	{
		pthread_mutex_init(&mutexes[i].mutex, NULL);
		mutexes[i].ready = 1;
		mutexes[i].cond = countdown_cond[i];
		i++;
	}
	threads = threads_creation(data, completed, mutexes, av);
	countdown_threads = cooldown_threads_creation(data, completed, mutexes, av);
	i = 0;
	while (i < av.num_cod)
	{
		pthread_join(threads[i], NULL);
		i++;
	}
	i = 0;
	while (i < av.num_cod)
	{
		pthread_join(countdown_threads[i], NULL);
		i++;
	}
	return (free(threads), free(mutexes), free(data), free(countdown_cond), free(completed), free(countdown_threads));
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
