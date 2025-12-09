#include "philo.h"

static void eat_routine( t_philo *philo)
{
    pthread_mutex_lock(philo->l_fork);
    print_message("has taken a fork", philo);
    pthread_mutex_lock(philo->r_fork);
    print_message("has taken a fork", philo);
    print_message("philo is eating",philo);

    pthread_mutex_lock(&philo->data->meal_time_lock);
    philo->last_meal_time=get_current_time();
    philo->meals_eaten++;
    pthread_mutex_unlock(&philo->data->meal_time_lock); 
    ft_usleep(philo->data->time_to_eat);
    pthread_mutex_unlock(philo->l_fork);
    pthread_mutex_unlock(philo->r_fork);
}

void sleep_routine(t_philo *philo)
{
    print_message("is sleeping\n", philo);
    ft_usleep(philo->data->time_to_sleep);
}

void *handle_one_philo(t_philo *philo)
{
    while ((philo->meals_eaten < philo->data->must_eat_count) && (!check_if_d(philo->data)))
    {
        //pthread_mutex_lock(philo->l_fork);
        print_message("has taken a fork", philo);
        print_message("philo is eating",philo);
        philo->meals_eaten++;
        philo->last_meal_time=get_current_time();
        ft_usleep(philo->data->time_to_eat);
        sleep_routine(philo);
        //pthread_mutex_unlock(philo->l_fork);  
    }
    return (NULL);
}

void *philo_routine(void *pointer)
{
    t_philo *philo =(t_philo *)pointer;
    if (philo->data->num_philo==1)
        return(handle_one_philo(philo));
    if (philo->id % 2 == 0)
        ft_usleep(10);
    while ((philo->meals_eaten < philo->data->must_eat_count) && (!check_if_d(philo->data)))
    {
        eat_routine(philo);
        sleep_routine(philo);
        print_message("is thinking", philo);
    }
    return NULL;
}
