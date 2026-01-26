/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monasser <monasser@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/23 11:08:40 by monasser          #+#    #+#             */
/*   Updated: 2026/01/26 15:53:38 by monasser         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

// void	ft_cooldown(t_thread_data *data, int cooldown)
// {
// 	usleep(cooldown);
// 	printf("COOLDOWN\n");
//     pthread_mutex_lock(&data->m1->mutex);
//     data->m1->ready = 1;
//     pthread_cond_broadcast(&data->m1->cond);
//     pthread_mutex_unlock(&data->m1->mutex);

//     pthread_mutex_lock(&data->m2->mutex);
//     data->m2->ready = 1;
//     pthread_cond_broadcast(&data->m2->cond);
//     pthread_mutex_unlock(&data->m2->mutex);
// }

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
		pthread_mutex_lock(&(data->m1->mutex));
		pthread_mutex_lock(&(data->m2->mutex));
		// while (!(data->m1->ready) || !(data->m2->ready))
		// {
		// 	printf("STILL ON COOLDOWN %d \n", i);
		// 	pthread_cond_wait(&(data->m1->cond), &(data->m1->mutex));
		// 	pthread_cond_wait(&(data->m2->cond), &(data->m2->mutex));
		// }
		printf("%d COMPILING \n", i);
		usleep(100000);
		// data->m1->ready = 0;
		// data->m2->ready = 0;
		comp++;
		pthread_mutex_unlock(&(data->m2->mutex));
		pthread_mutex_unlock(&(data->m1->mutex));
		//ft_cooldown(data, atoi(argv[7]));
		printf("%d DEBUGING \n", i);
		usleep(1000000);
		printf("%d REFACTORING \n", i);
		usleep(1000000);
	}
	return (NULL);
}

pthread_t	*threads_creation(int num_coders, t_thread_data	*data,
								t_mutex_cooldown *mutexes, char **argv)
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
			data[i].m1 = &mutexes[num_coders - 1];
			data[i].m2 = &mutexes[0];
		}
		else
		{
			data[i].m1 = &mutexes[i - 1];
			data[i].m2 = &mutexes[i];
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
	t_mutex_cooldown	*mutexes;
	t_thread_data	*data;
	int				i;
	pthread_cond_t	*countdown_cond;

	num_coders = atoi(argv[1]);
	mutexes = malloc(sizeof(t_mutex_cooldown) * num_coders);
	data = malloc(sizeof(t_thread_data) * num_coders);
	countdown_cond = malloc(sizeof(pthread_cond_t) * num_coders);
	if (!mutexes || !data || !countdown_cond)
		return ;
	i = 0;
	while (i < num_coders)
	{
		pthread_cond_init(&countdown_cond[i], NULL);
		i++;
	}
	i = 0;
	while (i < num_coders)
	{
		pthread_mutex_init(&mutexes[i].mutex, NULL);
		mutexes[i].ready = 1;
		mutexes[i].cond = countdown_cond[i];
		i++;
	}
	threads = threads_creation(num_coders, data, mutexes, argv);
	i = 0;
	while (i < num_coders)
	{
		pthread_join(threads[i], NULL);
		i++;
	}
	return (free(threads), free(mutexes), free(data), free(countdown_cond));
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
