#include "philo.h"

void	print_instruction(void)
{
	printf("\t\tWRONG INPUT!\n\n");
	printf("./philo nb_philos time_to_die ");
	printf("time_to_eat time_to_sleep ");
	printf("number_of_times_each_philosopher_must_eat ");
	printf("(optional argument)\n");
	printf("Example:\n\n");
	printf("./philo 4 800 200 200 5\n\n");
	printf("nb_philos: 1-200\n");
	printf("time_to_die: 60+\n");
	printf("time_to_eat: 60+\n");
	printf("time_to_sleep: 60+\n");
	printf("number_of_times_each_philosopher_must_eat: ");
	printf("0+\n");
}

void print_message(char *str, t_philo *philo)
{
    long long time;

    pthread_mutex_lock(&philo->data->write_lock);
    if (check_if_d(philo->data)) 
    {
         pthread_mutex_unlock(&philo->data->write_lock);
         return;
    }

    time = get_current_time() - philo->data->start_time;
    printf("%lld %d %s\n", time, philo->id, str);
    
    pthread_mutex_unlock(&philo->data->write_lock);
}