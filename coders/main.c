/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monasser <monasser@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/23 11:08:40 by monasser          #+#    #+#             */
/*   Updated: 2026/01/28 16:49:39 by monasser         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

// void	*ft_cooldown(void	*arg)
// {
// 	t_thread_data	*data;

// 	data = (t_thread_data *) arg;
// 	printf("COOLDOWN\n");
// 	usleep(data->av.d_cool);
// 	pthread_mutex_lock(&data->m1->mutex);
// 	data->m1->ready = 1;
// 	// pthread_cond_broadcast(&data->m1->cond);
// 	pthread_mutex_unlock(&data->m1->mutex);
// 	pthread_mutex_lock(&data->m2->mutex);
// 	data->m2->ready = 1;
// 	// pthread_cond_broadcast(&data->m2->cond);
// 	pthread_mutex_unlock(&data->m2->mutex);
// 	return (NULL);
// }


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

void	*ft_cooldown(void	*arg)
{
	t_thread_data	*data;

	data = (t_thread_data *) arg;
	while (!is_everyone_done(data->av.num_cod, data->av.req, (data->completed)))
	{
		//usleep((data->av.d_cool) * 1000);
		pthread_mutex_lock(&data->m1->mutex);
		while (data->m1->ready == 1 && !is_everyone_done(data->av.num_cod, data->av.req, (data->completed)))
		{
			pthread_cond_wait(&data->m1->cond, &data->m1->mutex);
			printf("HERE1\n");
		}
		data->m1->ready = 1;
		printf("COOLDOWN\n");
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

void	*thread_func(void *arg)
{
	t_thread_data	*data;
	int				i;
	t_av			av;

	data = (t_thread_data *) arg;
	i = data->id;
	av = data->av;
	while (!is_everyone_done(av.num_cod, av.req, (data->completed)))
	{
		pthread_mutex_lock(&(data->m1->mutex));
		pthread_mutex_lock(&(data->m2->mutex));
		// if (!(data->m1->ready) || !(data->m2->ready))
		// {
		// 	printf("STILL ON COOLDOWN %d \n", i);
		// 	pthread_mutex_unlock(&(data->m2->mutex));
		// 	pthread_mutex_unlock(&(data->m1->mutex));
		// 	usleep(500);
		// 	continue ;
		// }

		while (data->m1->ready == 0 )
			pthread_cond_wait(&data->m1->cond, &data->m1->mutex);
		while (data->m2->ready == 0)
			pthread_cond_wait(&data->m2->cond, &data->m2->mutex);


		///
		printf("%ld %d has taken a dongle\n", ft_calculate_time(data->start), i);
		printf("%ld %d has taken a dongle\n", ft_calculate_time(data->start), i);
		printf("%ld %d is compiling\n", ft_calculate_time(data->start), i);
		usleep(av.t_comp * 1000);
		data->m1->ready = 0;
		data->m2->ready = 0;
		//
		(data->completed)[i-1]++;
		int j = 0;
		while (j < av.num_cod)
		{
			printf("COMPLETED %d\n", (data->completed)[j]);
			j++;
		}
		//
		printf("FINISHED COMP\n");
		pthread_mutex_unlock(&(data->m1->mutex));
		pthread_mutex_unlock(&(data->m2->mutex));
		pthread_cond_broadcast(&data->m1->cond);
		pthread_cond_broadcast(&data->m2->cond);
		// pthread_create(&cooldown, NULL, ft_cooldown, data);
		printf("%ld %d is debugging\n", ft_calculate_time(data->start), i);
		usleep(av.t_debug * 1000);
		printf("%ld %d  is refactoring\n", ft_calculate_time(data->start), i);
		usleep(av.t_refac * 1000);
	}
	pthread_cond_broadcast(&data->m1->cond);
	pthread_cond_broadcast(&data->m2->cond);
	return (NULL);
}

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
		{
			data[i].m1 = &mutexes[av.num_cod - 1];
			data[i].m2 = &mutexes[0];
		}
		else
		{
			data[i].m1 = &mutexes[i - 1];
			data[i].m2 = &mutexes[i];
		}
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
		{
			data[i].m1 = &mutexes[av.num_cod - 1];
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
