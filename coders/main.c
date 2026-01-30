/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monasser <monasser@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/23 11:08:40 by monasser          #+#    #+#             */
/*   Updated: 2026/01/30 13:41:45 by monasser         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	threads_creation(t_code_data *c_data, t_av av)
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

static void	ft_mutex_cond_setup(t_code_data	*c_data, t_av av)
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

static void	ft_threads_join(t_code_data *c_data, t_av av)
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

static void	ft_setup(t_av av)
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
