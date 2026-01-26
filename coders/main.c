/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monasser <monasser@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/23 11:08:40 by monasser          #+#    #+#             */
/*   Updated: 2026/01/26 14:59:50 by monasser         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	*thread_func(void *arg)
{
	t_thread_data	*data;
	int				i;
	int				comp;
	char			**argv;

	data = (t_thread_data *) arg;
	i = data->id;
	comp = 0;
	argv = data->argv;
	while (comp < atoi(argv[6]))
	{
		pthread_mutex_lock(data->mutex1);
		pthread_mutex_lock(data->mutex2);
		printf("%d COMPILING \n", i);
		usleep(100000);
		comp++;
		pthread_mutex_unlock(data->mutex2);
		pthread_mutex_unlock(data->mutex1);
		printf("%d DEBUGING \n", i);
		usleep(1000000);
		printf("%d REFACTORING \n", i);
		usleep(1000000);
	}
	return (NULL);
}

pthread_t	*threads_creation(int num_coders, t_thread_data	*data,
								pthread_mutex_t *mutexes, char **argv)
{
	int				i;
	pthread_t		*threads;

	i = 0;
	threads = malloc(sizeof(pthread_t) * num_coders);
	while (i < num_coders)
	{
		data[i].id = i + 1;
		data[i].argv = argv;
		if (i == 0)
		{
			data[i].mutex1 = &mutexes[num_coders - 1];
			data[i].mutex2 = &mutexes[0];
		}
		else
		{
			data[i].mutex1 = &mutexes[i - 1];
			data[i].mutex2 = &mutexes[i];
		}
		pthread_create(&threads[i], NULL, thread_func, &data[i]);
		i++;
	}
	return (threads);
}

void	ft_setup(char **argv)
{
	int				num_coders;
	pthread_t		*threads;
	pthread_mutex_t	*mutexes;
	t_thread_data	*data;
	int				i;

	num_coders = atoi(argv[1]);
	mutexes = malloc(sizeof(pthread_mutex_t) * num_coders);
	i = 0;
	while (i < num_coders)
	{
		pthread_mutex_init(&mutexes[i], NULL);
		i++;
	}
	data = malloc(sizeof(t_thread_data) * num_coders);
	threads = threads_creation(num_coders, data, mutexes, argv);
	i = 0;
	while (i < num_coders)
	{
		pthread_join(threads[i], NULL);
		i++;
	}
	return (free(threads), free(mutexes), free(data));
}

int	main(int argc, char **argv)
{
	if (argc == 9)
	{
		if (atoi(argv[1]) <= 1)
		{
			write(1, "Error: Not enough Coders/Dongles", 27);
			return (0);
		}
		ft_setup(argv);
	}
	else
		write(1, "Error: Not enough arguments", 27);
	return (0);
}
