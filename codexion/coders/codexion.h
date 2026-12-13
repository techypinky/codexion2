#ifndef CODEXION_H
# define CODEXION_H

# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <string.h>
# include <limits.h>
# include <pthread.h>
# include <sys/time.h>
# include <time.h>
# include <stdbool.h>

typedef struct s_args
{
	int number_of_coders;
	int time_to_burnout;
	int time_to_compile;
	int time_to_debug;
	int time_to_refactor;
	int number_of_compiles_required;
	int dongle_cooldown;
	int scheduler;
} t_args;

typedef struct s_coder t_coder;
typedef struct s_manager t_manager;

typedef struct s_request
{
	t_coder *coder;
	long long deadline;
	unsigned long long sequence;
} t_request;

typedef struct s_dongle
{
	int id;
	long long cooldown_end;
	bool is_used;
	pthread_mutex_t mutex;
	t_request *heap;
	int heap_size;
	int heap_capacity;
} t_dongle;

struct s_coder
{
	int id;
	int number_of_compiles_required;
	long long last_compile_start;
	long long deadline;
	unsigned long long request_sequence;
	bool finished;
	t_dongle *left_dongle;
	t_dongle *right_dongle;
};

typedef struct s_event
{
	unsigned long generation;
} t_event;

typedef struct s_routine_arg
{
	t_coder *coder;
	t_manager *manager;
} t_routine_arg;

struct s_manager
{
	t_args *arg;
	t_coder *coders;
	t_dongle *dongles;
	pthread_t *coders_threads;
	t_routine_arg *routine_args;
	pthread_t monitor_thread;
	int threads_created;
	int dongles_initialized;														
	bool monitor_created;
	bool state_mutex_initialized;
	bool printf_mutex_initialized;
	bool cond_initialized;
	bool is_ended;
	long long start_timestamp;
	unsigned long long next_sequence;
	pthread_mutex_t state_mutex;
	pthread_mutex_t printf_mutex;
	pthread_cond_t state_cond;
	t_event state_event;
};

/* Arguments and initialization */
t_args *get_args(int argc, char **argv);
void *ft_calloc(size_t count, size_t size);
t_manager *init_manager(int argc, char **argv);
void free_all(t_manager *mng);

/* Time */
long long get_time_ms(void);
long long get_rel_time(t_manager *mng);
void wait_ms(t_manager *mng, int duration);

/* Heap */
void	sift_up(t_manager *mng, t_dongle *d, int i);
void	sift_down(t_manager *mng, t_dongle *d, int i);
void	heap_remove_at(t_manager *mng, t_dongle *d, int i);
void heap_push(t_manager *mng, t_dongle *dongle, t_coder *coder);
void heap_remove(t_manager *mng, t_dongle *dongle, t_coder *coder);
t_coder *heap_top(t_dongle *dongle);

/* Simulation and monitor */
int start_simulation(t_manager *mng);
void    short_wait(t_manager *mng);
int     dongles_available(t_coder *coder, t_manager *mng);
void    acquire_dongles(t_coder *coder, t_manager *mng);
void    release_dongles(t_coder *coder, t_manager *mng);
void *coder_routine(void *arg);
void *monitor_routine(void *arg);
void compile_coder(t_coder *coder, t_manager *mng);
void debug_coder(t_coder *coder, t_manager *mng);
void refactor_coder(t_coder *coder, t_manager *mng);

/* Shared state and logging */
void log_event(t_manager *mng, t_coder *coder, const char *message);
void set_ended(t_manager *mng);
void event_notify_locked(t_manager *mng);
void event_wait_locked(t_manager *mng, unsigned long generation,
		const struct timespec *timeout);

#endif
