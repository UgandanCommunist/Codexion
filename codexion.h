#ifndef CODEXION_H
# define CODEXION_H
# include <pthread.h>
# include <stdio.h>
# include <unistd.h>
# include <stdlib.h>
# include <sys/time.h>

typedef struct s_list	t_list; // done
typedef struct s_heap	t_heap; // done
typedef struct s_dongle	t_dongle; // done
typedef struct s_coder	t_coder; // done
typedef struct s_sim	t_sim; // done

/* ^^^ Struct definitions ^^^ */

typedef struct s_list
{
	void	*content;
	struct s_list	*next;
}	t_list;

typedef struct s_heap
{
	t_coder	*arr[2];
	int	size;
	int scheduler;
	int time_to_burnout;
}	t_heap;

/* ^^^ Basic linked list + heap queue definition ^^^ */

typedef struct	s_dongle
{
	int	id;
	int	state; // 1 == in-use | 0 == free
	int	available_at;
	int	granted_to; // coder_id allowed to take dongle | 0 == none
	int	dongle_cd;
	pthread_mutex_t	lock;
	pthread_cond_t	cond;
	t_heap wait_queue;
} t_dongle;

typedef struct s_coder
{
	int	id;
	pthread_t thread;
	t_dongle	*left_dongle;
	t_dongle	*right_dongle;
	int	request_arrival_time;
	int	state; // 0 == waiting | 1 == compiling | 2 == debugging | 3 == refactoring
	int	last_compile_start;
	int	compiles_done;
	pthread_mutex_t state_mutex;
	t_sim	*sim;
}	t_coder;

typedef struct	s_sim
{
	t_coder	*coders;
	t_dongle	*dongles;
	int	*data; // data array storing all args in order as (int)
	long	sim_start_time;
	pthread_mutex_t	log_mutex;
	int	stop_flag;
	pthread_mutex_t stop_mutex;
	pthread_cond_t	stop_cond;
}	t_sim;

/* ^^^ Dongle, Coder and Sim stuct definitons ^^^ */

int	ft_atoi(const char *num); // done, does not mimic POSIX behaviour
int ft_strcmp(const char *s1, const char *s2); // done
size_t ft_strlen(const char *s); // done
int	check_args(char **av, t_list **collector); // done
char	*ft_strtrim(char const *s1, char const *set, t_list **collector); // done

/* ^^^ Parsing and string manipulation ^^^ */

void	ft_error(t_list **collector, char *message); // done
t_list	*ft_listnew(void *content); // done
void	ft_listaddfront(t_list **head, t_list *new_node); // done
void	*ft_malloc(size_t elsize, t_list **head); // done
void	free_all(t_list **head); // done

/* ^^^ Error handling and garbage collection ^^^ */

void	ft_swap(t_coder **coder_a, t_coder **coder_b); // done
int	compare(t_heap *pq, t_coder *coder_a, t_coder *coder_b); // done
void	heapifyup(t_heap *pq, int index); // done
void	enqueue(t_heap *pq, t_coder *coder); // done
void	heapifydown(t_heap *pq, int index); // done
t_coder	*dequeue(t_heap *pq); // done
t_coder	*peek(t_heap *pq); // done

/* ^^^ Heap utils ^^^ */

int	now_elapsed_ms(t_sim *sim); // done
struct timespec	ms_to_timespec(long ep_ms); // done
int	sim_should_stop(t_sim *sim); // done
void	set_stop_flag(t_sim *sim, int num_dongles); // done
void	log_state(t_sim *sim, int coder_id, const char *msg); // done
void	interruptible_sleep(t_sim *sim, int ms);

/* ^^^ Timer helpers ^^^ */

void	request(t_sim *sim, t_dongle *dongle, t_coder *coder); // done
void	release_dongle(t_sim *sim, t_dongle *dongle); // done
void	acquire_dongles(t_sim *sim, t_coder *coder); // done
void	release_dongles(t_sim *sim, t_coder *coder); // done
void	*coder_routine(void *arg); // done
int	all_coders_done(t_sim *sim); // done
int	coder_reached_quota(t_sim *sim, t_coder *coder); // done
void	maybe_finish_sim(t_sim *sim);
void	*monitor_routine(void *arg); // done

/* ^^^ Thread management ^^^ */

t_sim	*init_sim(int *data, t_list **collector); // done
void	init_dongles(t_sim *sim, int n);
void	init_coders(t_sim *sim, int n);
void	run_simulation(t_sim *sim);
void	cleanup_sim(t_sim *sim);

/* ^^^ Simulation helpers ^^^ */
#endif
