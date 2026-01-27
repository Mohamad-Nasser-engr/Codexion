/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monasser <monasser@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/23 11:07:42 by monasser          #+#    #+#             */
/*   Updated: 2026/01/27 16:16:22 by monasser         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <unistd.h>
# include <stdio.h>
# include <pthread.h>
# include <stdlib.h>
# include <sys/time.h>

typedef struct s_mutex_cooldown {
	pthread_mutex_t	mutex;
	int				ready;
	pthread_cond_t	cond;
}	t_mutex_cooldown;

typedef struct s_thread_data {
	int					id;
	t_mutex_cooldown	*m1;
	t_mutex_cooldown	*m2;
	char				**argv;
	struct timeval		start;
}	t_thread_data;

#endif