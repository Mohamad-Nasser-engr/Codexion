/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monasser <monasser@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/23 11:07:42 by monasser          #+#    #+#             */
/*   Updated: 2026/01/29 10:31:24 by monasser         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <unistd.h>
# include <stdio.h>
# include <pthread.h>
# include <stdlib.h>
# include <sys/time.h>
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
}	t_thread_data;

void	*ft_cooldown(void	*arg);
void	*thread_func(void *arg);

#endif