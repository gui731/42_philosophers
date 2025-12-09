#include "philo.h"

int check_if_d(t_data *data)
{
    int dead;

    pthread_mutex_lock(&data->dead_lock);
    dead = data->dead_flag;
    pthread_mutex_unlock(&data->dead_lock);
    return dead;
}

void set_dead(t_data *data)
{
    pthread_mutex_lock(&data->dead_lock);
    data->dead_flag= 1;
    pthread_mutex_unlock(&data->dead_lock);
}

void *monitor_routine(void *arg)
{
    t_data *data;
    int     i;

    data = (t_data *)arg;

    while (!check_if_d(data))
    {
        i = 0;
        while (i < data->num_philo)
        {
            pthread_mutex_lock(&data->philo[i].data->meal_time_lock);

            long last_meal = data->philo[i].last_meal_time;
            long now = get_current_time();

            pthread_mutex_unlock(&data->philo[i].data->meal_time_lock);

            if ((now - last_meal) > data->time_to_die)
            {
                print_message("died", &data->philo[i]);
                set_dead(data);
                return NULL;
            }
            i++;
        }
        usleep(100); // reduce CPU usage
    }
    return NULL;
}
