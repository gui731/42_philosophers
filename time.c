
#include "philo.h"

long long get_current_time(void)
{
    struct timeval time;
    if (gettimeofday(&time, NULL)==-1)
        write(2, "get time of day error\n", 22);
    return (time.tv_sec*1000+time.tv_usec/1000);
}

int ft_usleep (size_t miliseconds)
{
    size_t start;
    start = get_current_time();
    while ((get_current_time() - start) < miliseconds)
    {
        usleep(100);
    }
    return 0;
}