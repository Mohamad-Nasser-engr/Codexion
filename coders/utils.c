/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monasser <monasser@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/30 13:32:27 by monasser          #+#    #+#             */
/*   Updated: 2026/02/03 11:49:56 by monasser         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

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

int	is_everyone_done(t_thread_data	*data)
{
	int	i;

	i = 0;
	while (i < data->av.num_cod)
	{
		if (data->completed[i] < data->av.req)
			return (0);
		i++;
	}
	return (1);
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
