/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monasser <monasser@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/23 11:07:42 by monasser          #+#    #+#             */
/*   Updated: 2026/01/29 17:19:22 by monasser         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <unistd.h>
# include <stdio.h>
# include <pthread.h>
# include <stdlib.h>
# include <sys/time.h>
#include <errno.h>
# include <string.h>

typedef struct s_av {
	int		num_cod;
	int		t_burn;
	int		t_comp;
	int		t_debug;
	int		t_refac;
	int		req;
	int		d_cool;
	char	*sch;
}	t_av;

typedef struct s_mutex_cooldown {
	pthread_mutex_t	mutex;
	int				ready;
	pthread_cond_t	cond;
}	t_mutex_cooldown;

typedef struct s_thread_data {
	int					id;
	t_mutex_cooldown	*m1;
	t_mutex_cooldown	*m2;
	t_av				av;
	struct timeval		start;
	int					*completed;
	int					*burn;
	//
	pthread_mutex_t	burn_mutex; // specific mut
	pthread_cond_t	burn_cond;
	//
}	t_thread_data;

typedef struct s_code_data {
	pthread_t			*threads;
	pthread_t			*countdown_threads;
	pthread_t			*burn_threads;
	t_mutex_cooldown	*mutexes;
	t_thread_data		*data;
	pthread_cond_t		*countdown_cond;
	int					*completed;
	int					*burn;
	//
	pthread_mutex_t	*burn_mutex; // list of mut burn
	pthread_cond_t	*burn_cond;
	//
}	t_code_data;

void		*ft_cooldown(void	*arg);
void		*thread_func(void *arg);
t_av		ft_init_av(char **argv);
int	is_everyone_done(int num_coders, int req, int *completed);
long	ft_calculate_time(struct timeval start);

#endif