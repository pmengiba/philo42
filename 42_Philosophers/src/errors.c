#include "../include/philo.h"

int print_error(char *msg)
{
    write(2, &msg, ft_strlen(msg));
    return (1);
}