#include "../include/philo.h"

long    ft_atol(const char *str)
{
    long    result;

    result = 0;
    if (*str == '+')
        str++;
    if (*str == '\0')
        return (0);
    while (*str >= '0' && *str <= '9')
    {
        if (result > (LONG_MAX - (*str - '0')) / 10)
            return (LONG_MAX);
        result = result * 10 + (*str - '0');
        str++;
    }
    return (result);
}

int ft_strlen(const char *str)
{
    int len = 0;
    while (str[len] != '\0')
        len++;
    return len;
}

#include <sys/time.h>

long get_time(void)
{
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return (tv.tv_sec * 1000 + tv.tv_usec / 1000);
}

void ft_usleep(long time)
{
    long start;
    
    start = get_time();
    while ((get_time() - start) < time)
        usleep(100);
}

void print_status(t_philo *philo, char *status)
{
    long timestamp;
    
    pthread_mutex_lock(&philo->data->death_mutex);
    if (philo->data->someone_died)
    {
        pthread_mutex_unlock(&philo->data->death_mutex);
        return;
    }
    pthread_mutex_unlock(&philo->data->death_mutex);
    
    timestamp = get_time() - philo->data->start_time;
    pthread_mutex_lock(&philo->data->print_mutex);
    printf("%ld %d %s\n", timestamp, philo->id, status);
    pthread_mutex_unlock(&philo->data->print_mutex);
}

int check_death(t_philo *philo)
{
    pthread_mutex_lock(&philo->data->death_mutex);
    if (philo->data->someone_died)
    {
        pthread_mutex_unlock(&philo->data->death_mutex);
        return (1);
    }
    pthread_mutex_unlock(&philo->data->death_mutex);
    return (0);
}