
#include "philo.h"

static void cleanup_mutexes(t_data *data)
{
    int i;

    i = 0;
    while (i < data->num_philo)
    {
        pthread_mutex_destroy(&data->forks[i]);
        i++;
    }

    pthread_mutex_destroy(&data->write_lock);
    pthread_mutex_destroy(&data->meal_time_lock);
    pthread_mutex_destroy(&data->dead_lock);
}


int main(int argc, char **argv)
{
    t_data  *data;
    t_philo *philo;
    int     i;
    
    i = 0;
    if (check_args(argc, argv) == 1)
    {
        
		print_instruction();
		return (1);
	    
    }
    data = malloc(sizeof(t_data));
    if (!data || init_data(data, argc, argv) != 0)
        return (printf("Init error\n"), 1);
    philo = data->philo;
    init_philos(philo, data);
    if (pthread_create(&data->monitor_thread, NULL, monitor_routine, data) != 0)
        return (printf("Monitor thread error\n"), 1);
    while (i < data->num_philo)
    {
        if (pthread_create(&philo[i].threat_id, NULL, philo_routine, &data->philo[i]) != 0)
            return (printf("Thread error\n"), 1);
        i++;
    }
    i = 0;
    while (i < data->num_philo)
    {
        pthread_join(philo[i].threat_id, NULL);
        i++;
    }
    pthread_join(data->monitor_thread, NULL);
    cleanup_mutexes(data);
    free(data->forks);
    free(philo);
    free(data);
    
    return (0);
}