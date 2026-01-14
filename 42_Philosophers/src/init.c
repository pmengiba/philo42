#include "../include/philo.h"

void	init_philos(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->n)
	{
		data->philos[i].id = i + 1;
		data->philos[i].left = i;
		data->philos[i].right = (i + 1) % data->n;
		data->philos[i].last_meal = data->start_time;
		data->philos[i].meals_eaten = 0;
		data->philos[i].data = data;
		pthread_mutex_init(&data->philos[i].meal_mutex, NULL);
		i++;
	}
}

static void	init_mutexes(t_data *data)
{
	int	i;

	pthread_mutex_init(&data->print_mutex, NULL);
	pthread_mutex_init(&data->death_mutex, NULL);
	i = 0;
	while (i < data->n)
	{
		pthread_mutex_init(&data->forks[i], NULL);
		i++;
	}
}

void	init_data(t_data *data)
{
	data->n = data->number_of_philosophers;
	data->someone_died = 0;
	data->start_time = get_time();
	data->forks = malloc(sizeof(pthread_mutex_t) * data->n);
	data->philos = malloc(sizeof(t_philo) * data->n);
	init_mutexes(data);
	init_philos(data);
}

void	cleanup_data(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->n)
	{
		pthread_mutex_destroy(&data->forks[i]);
		pthread_mutex_destroy(&data->philos[i].meal_mutex);
		i++;
	}
	pthread_mutex_destroy(&data->print_mutex);
	pthread_mutex_destroy(&data->death_mutex);
	free(data->forks);
	free(data->philos);
}

int	handle_one_philo(t_data *data)
{
	printf("0 1 has taken a fork\n");
	ft_usleep(data->time_to_die);
	printf("%d 1 died\n", data->time_to_die);
	return (0);
}
