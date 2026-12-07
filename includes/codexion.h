/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbalderr <lbalderr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 13:42:29 by lbalderr          #+#    #+#             */
/*   Updated: 2026/12/07 14:52:39 by lbalderr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include "heap.h"
# include <pthread.h>
# include <sys/time.h>
# include <time.h>
# include <unistd.h>

# define LOG_TAKE		"has taken a dongle"
# define LOG_COMPILE	"is compiling"
# define LOG_DEBUG		"is debugging"
# define LOG_REFACTOR	"is refactoring"
# define LOG_BURNOUT	"burned out"

typedef struct s_config
{
	int		num_coders;
	long	time_to_burnout;
	long	time_to_compile;
	long	time_to_debug;
	long	time_to_refactor;
	int		required_compiles;
	long	dongle_cooldown;
	t_sched	sched;
}	t_config;

typedef struct s_dongle
{
	int				id;
	pthread_mutex_t	mutex;
	pthread_cond_t	cond;
	int				holder;
	long			available_at;
	long			next_ticket;
	t_heap			queue;
}	t_dongle;

typedef struct s_sim	t_sim;

typedef struct s_coder
{
	int				id;
	pthread_t		thread;
	pthread_mutex_t	state_mutex;
	long			last_compile_start;
	int				compile_count;
	t_dongle		*first_dongle;
	t_dongle		*second_dongle;
	t_sim			*sim;
}	t_coder;

typedef struct s_sim
{
	t_config		cfg;
	long			start_time;
	int				stop;
	pthread_mutex_t	stop_mutex;
	pthread_mutex_t	log_mutex;
	t_dongle		*dongles;
	t_coder			*coders;
	pthread_t		monitor;
	int				sync_ready;
	int				dongles_ready;
	int				coders_ready;
}	t_sim;

int				parse_args(int argc, char **argv, t_config *cfg);
void			log_event(t_sim *sim, int coder_id, const char *msg);
long			get_time_ms(void);
long			sim_time_ms(long start_time);
void			precise_sleep(t_sim *sim, long duration_ms);
struct timespec	ms_to_abs_timespec(long target_ms);
int				is_stopped(t_sim *sim);
void			request_stop(t_sim *sim);
void			wake_all_dongles(t_sim *sim);
void			reset_compile_timer(t_coder *coder);
void			increment_compile_count(t_coder *coder);
long			get_deadline(t_coder *coder);
int				get_compile_count(t_coder *coder);
int				all_coders_done(t_sim *sim);
int				dongle_enqueue(t_coder *coder, t_dongle *dongle);
int				dongle_acquire(t_coder *coder, t_dongle *dongle);
void			dongle_release(t_dongle *dongle, long cooldown);
int				take_dongles(t_coder *coder);
void			release_dongles(t_coder *coder);
void			*coder_routine(void *arg);
void			*monitor_routine(void *arg);
int				threads_start(t_sim *sim);
void			threads_join(t_sim *sim);
int				cleanup_sim(t_sim *sim, int ret);
int				init_sync(t_sim *sim);
int				init_dongles(t_sim *sim);
int				init_coders(t_sim *sim);

#endif
