/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monasser <monasser@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/23 11:08:40 by monasser          #+#    #+#             */
/*   Updated: 2026/02/03 11:48:15 by monasser         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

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
	i = 0;
	while (i < av.num_cod)
	{
		pthread_join(c_data->burn_threads[i], NULL);
		i++;
	}
}

static void	ft_destroy(t_code_data *c_data, t_av av)
{
	int	i;

	i = 0;
	while (i < av.num_cod)
	{
		pthread_mutex_destroy(&c_data->burn_mutex[i]);
		pthread_mutex_destroy(&c_data->mutexes[i].mutex);
		i++;
	}
	i = 0;
	while (i < av.num_cod)
	{
		pthread_cond_destroy(&c_data->burn_cond[i]);
		pthread_cond_destroy(&c_data->mutexes[i].cond);
		i++;
	}
	return (free(c_data->threads), free(c_data->mutexes),
		free(c_data->data), free(c_data->countdown_cond),
		free(c_data->completed), free(c_data->countdown_threads),
		free(c_data->burn_cond), free(c_data->burn_mutex),
		free(c_data->burn_threads));
}

static void	ft_setup(t_av av)
{
	int			i;
	t_code_data	c_data;
	int			burn;

	if (av.t_burn < 0 || av.t_comp < 0 || av.t_debug < 0
		|| av.t_refac < 0 || av.req < 0 || av.d_cool < 0)
	{
		write(1, "Error: Invalid Arguments\n", 26);
		return ;
	}
	i = ft_set_data(&c_data, av);
	if (i == -1)
		return ;
	if (init_scheduler(&c_data, av.num_cod) == -1)
		return ;
	burn = 0;
	c_data.burn = &burn;
	ft_mutex_cond_setup(&c_data, av);
	threads_creation(&c_data, av);
	ft_threads_join(&c_data, av);
	destroy_scheduler(&c_data);
	return (ft_destroy(&c_data, av));
}

int	main(int argc, char **argv)
{
	t_av	av;

	if (argc == 9)
	{
		if (input_validate(argv) == -1)
			return (0);
		av = ft_init_av(argv);
		if (av.num_cod <= 1)
		{
			write(1, "Error: Invalid Arguments\n", 26);
			return (0);
		}
		if (strcmp(av.sch, "fifo") != 0 && strcmp(av.sch, "edf") != 0)
		{
			write(1, "Error: Invalid Arguments\n", 26);
			return (0);
		}
		ft_setup(av);
	}
	else
		write(1, "Error: Not enough arguments\n", 28);
	return (0);
}
