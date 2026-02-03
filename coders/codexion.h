/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monasser <monasser@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/23 11:07:42 by monasser          #+#    #+#             */
/*   Updated: 2026/02/03 11:43:09 by monasser         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <unistd.h>
# include <stdio.h>
# include <pthread.h>
# include <stdlib.h>
# include <sys/time.h>
# include <errno.h>
# include <string.h>
# include <limits.h>

typedef struct s_code_data	t_code_data;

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

typedef struct s_sched {
	pthread_mutex_t	mutex;
	pthread_cond_t	cond;
	int				*queue;
	int				queue_size;
	int				*waiting;
}	t_sched;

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
	struct timeval		last_compile;
	int					*completed;
	int					*burn;
	pthread_mutex_t		*burn_mutex;
	pthread_cond_t		*burn_cond;
	t_code_data			*args;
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
	pthread_mutex_t		*burn_mutex;
	pthread_cond_t		*burn_cond;
	t_sched				sched;
}	t_code_data;

void		*ft_cooldown(void	*arg);
void		*is_burn(void *arg);
void		*thread_func(void *arg);
t_av		ft_init_av(char **argv);
int			is_everyone_done(t_thread_data	*data);
long		ft_calculate_time(struct timeval start);
int			ft_set_data(t_code_data	*c_data, t_av av);
void		ft_set_thread_data(int i, t_code_data *c_data,
				t_av av, struct timeval start);
void		ft_thread_lock(t_thread_data *data);
void		ft_thread_unlock_broad(t_thread_data *data, int is_locked);
void		ft_comp(t_thread_data *data);
void		ft_deb_ref(t_thread_data *data);
void		threads_creation(t_code_data *c_data, t_av av);
int			init_scheduler(t_code_data *args, int count);
void		destroy_scheduler(t_code_data *args);
void		wait_scheduler(t_code_data *args, t_thread_data *data);
void		ft_help(t_code_data *args);
int			input_validate(char **argv);

#endif