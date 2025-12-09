# ifndef  PHILO_H
#define PHILO_H

# include <sys/time.h>
# include <stdio.h>
# include <pthread.h>
# include <stdlib.h>
#include <unistd.h>
typedef struct s_philo t_philo;

typedef struct s_data
{
    long start_time;
    int num_philo;
    int time_to_die;
    int time_to_eat;
    int time_to_sleep;
    int must_eat_count;
    int dead_flag;
    t_philo *philo;
    //pthread_t *t_philo;
    pthread_t       monitor_thread;

    pthread_mutex_t write_lock;
    pthread_mutex_t dead_lock;
    pthread_mutex_t meal_time_lock;
    pthread_mutex_t *forks; 


} t_data;

typedef struct s_philo
{
    int id;
    int meals_eaten;
    long last_meal_time;
    t_data *data;
    pthread_mutex_t *l_fork;
    pthread_mutex_t *r_fork;
    //pthread_mutex_t meal_time_lock; // change to data
    //pthread_mutex_t *meal_fork;
    pthread_t threat_id;

} t_philo;

int init_philos(t_philo *philo, t_data *data);
int init_data (t_data *data, int argc, char **argv);
int	ft_atoi(char *str);
void print_message(char *str, t_philo *philo);
void *wait_for_completion(void *arg);
//int not_dead(t_philo *philo);
long long get_current_time(void);
int ft_usleep (size_t miliseconds);
void *philo_routine(void *pointer);
int check_args(int argc, char **argv);
void	print_instruction(void);
void print_message(char *str, t_philo *philo);
//int not_dead(t_philo *philo);
int check_if_all_ate(t_data *data);
int check_if_d(t_data *data);

void *monitor_routine(void *arg);

#endif