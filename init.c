#include "philo.h"

int	ft_atoi(char *str)
{
	int		count;
	long	result;
	int		sign;

	count = 0;
	result = 0;
	sign = 1;
	while (str[count] == '\r' || str[count] == '\t' || str[count] == ' '
		|| str[count] == '\f' || str[count] == '\v' || str[count] == '\n')
		count++;
	if (str[count] == '-')
	{
		sign = -1;
		count++;
	}
	else if (str[count] == '+')
		count++;
	if (!(str[count] >= '0' && str[count] <= '9'))
		return (0);
	while (str[count] >= '0' && str[count] <= '9')
		result = result * 10 + (str[count++] - '0');
	return (result * sign);
}

int	malloc_data(t_data *data)
{
	data->philo = malloc(sizeof(t_philo) * data->num_philo);
	if (data->philo == NULL)
		return (1);
	return (0);
}
int init_data(t_data *data, int argc, char **argv)
{
    int i = 0;
    
    data->start_time = get_current_time();
    data->num_philo = ft_atoi(argv[1]);
    data->time_to_die = ft_atoi(argv[2]);
    data->time_to_eat = ft_atoi(argv[3]);
    data->time_to_sleep = ft_atoi(argv[4]);
    if (argc == 6)
        data->must_eat_count = ft_atoi(argv[5]);
    else
        data->must_eat_count = 100000;

    data->dead_flag = 0;

    pthread_mutex_init(&data->write_lock, NULL);
    pthread_mutex_init(&data->dead_lock, NULL);
    pthread_mutex_init(&data->meal_time_lock, NULL);
    
    data->forks = malloc(sizeof(pthread_mutex_t)*data->num_philo);
    if (!data->forks)
        return (printf("Error malloc"), 0);
    while (i < data->num_philo)
    {
        pthread_mutex_init(&data->forks[i], NULL);
        i++;
    }
    return malloc_data(data);
}

int init_philos(t_philo *philo, t_data *data)
{
    int i = 0;
    while (i < data->num_philo)
    {
        philo[i].id = i + 1;
        philo[i].meals_eaten = 0;
        philo[i].last_meal_time = data->start_time;
        philo[i].data = data;
        philo[i].l_fork = &data->forks[i];
        if (i == 0)
            philo[i].r_fork = &data->forks[data->num_philo - 1];
        else
            philo[i].r_fork = &data->forks[i - 1];
        i++;
    }
    return (1);
}
