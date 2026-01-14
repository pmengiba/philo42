#ifndef PHILO_H
#define PHILO_H

 #include <unistd.h>
 #include <stdio.h>
 #include <pthread.h>
 #include <stdlib.h>
 #include <limits.h>
 #define  ERR_ARGS "Error: Invalid number of arguments.\n"
 #define  ERR_VAL "Error: Arguments must be positive integers.\n"
 typedef struct s_philo t_philo;
 typedef struct s_data
 {
    int            number_of_philosophers;
    int            time_to_die;
    int            time_to_eat;
    int            time_to_sleep;
    int            number_of_meals;
    int            n;
    pthread_mutex_t *forks;
    t_philo        *philos;
    long           start_time;
    pthread_mutex_t print_mutex;
    pthread_mutex_t death_mutex;
    int            someone_died;
    pthread_t      monitor;
 }              t_data;
 typedef struct s_philo
 {
    int             id;
    pthread_t       thread;
    int             left;
    int             right;
    long            last_meal;
    int             meals_eaten;
    pthread_mutex_t meal_mutex;
    t_data         *data;
 }             t_philo;

void	*philo_routine(void *arg);

int		parse_args(int argc, char **argv, t_data *data);

int		print_error(char *msg);

long	ft_atol(const char *str);
int		ft_strlen(const char *str);
long	get_time(void);
void	ft_usleep(long time);
void	print_status(t_philo *philo, char *status);
int		check_death(t_philo *philo);

int		create_philos(t_data *d);
void	join_threads(t_data *d);
int		all_ate_enough(t_data *data);

void	*monitor_routine(void *arg);

void	init_philos(t_data *data);
void	init_data(t_data *data);
void	cleanup_data(t_data *data);
int		handle_one_philo(t_data *data);

 #endif