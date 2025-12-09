#include "philo.h"

static int is_valid_number(char *str)
{
    int i;

    i = 0;
    if (str[i] == '+' || str[i] == ' ')
        i++;
    while (str[i])
    {
        if (str[i] < '0' || str[i] > '9' || str[i] == ' ')
            return 0;
        i++;
    }
    return 1;
}

int check_args(int argc, char **argv)
{
    int i;

    i = 1;
    if (argc < 5 || argc > 6)
    {
        printf("Error: Wrong number of parameter\n");
        return 1;
    }
    
    while (i < argc)
    {
        if (!is_valid_number(argv[i]))
        {
            printf("Error: Wrong number of parameter\n");
            return 1;
        }
        i++;
    }
    return 0;

}