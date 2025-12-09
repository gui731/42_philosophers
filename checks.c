#include "philo.h"

int check_if_all_ate(t_data *data)
{
    int i;
    int finished_eating;

    if (data->must_eat_count == -1) 
        return (0);

    i = 0;
    finished_eating = 0;
    while (i < data->num_philo)
    {
        pthread_mutex_lock(&data->meal_time_lock);
        if (data->philo[i].meals_eaten >= data->must_eat_count)
            finished_eating++;
        
        pthread_mutex_unlock(&data->meal_time_lock);
        i++;
    }
    if (finished_eating == data->num_philo)
    {
        pthread_mutex_lock(&data->dead_lock);
        data->dead_flag = 1;
        pthread_mutex_unlock(&data->dead_lock);
        return (1);
    }

    return (0);
}

/*int not_dead(t_philo *philo)
{
    int ret;

    pthread_mutex_lock(&philo->data->dead_lock);
    if (philo->data->dead_flag == 1)
        ret = 0;
    else
        ret = 1;
    pthread_mutex_unlock(&philo->data->dead_lock);
    return (ret);
}*/