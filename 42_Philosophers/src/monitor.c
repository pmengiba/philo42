#include "../include/philo.h"

static void	print_death(t_data *data, int philo_id)
{
	pthread_mutex_lock(&data->death_mutex);
	if (!data->someone_died)
	{
		data->someone_died = 1;
		pthread_mutex_lock(&data->print_mutex);
		printf("%ld %d died\n", get_time() - data->start_time, philo_id);
		pthread_mutex_unlock(&data->print_mutex);
	}
	pthread_mutex_unlock(&data->death_mutex);
}

static int	check_philo_death(t_data *data, int i)
{
	long	current_time;
	long	time_since_meal;

	pthread_mutex_lock(&data->philos[i].meal_mutex);
	current_time = get_time();
	time_since_meal = current_time - data->philos[i].last_meal;
	pthread_mutex_unlock(&data->philos[i].meal_mutex);
	if (time_since_meal > data->time_to_die)
	{
		print_death(data, data->philos[i].id);
		return (1);
	}
	return (0);
}

static int	check_all_philos(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->n)
	{
		if (check_philo_death(data, i))
			return (1);
		i++;
	}
	return (0);
}

void	*monitor_routine(void *arg)
{
	t_data	*data;

	data = (t_data *)arg;
	while (1)
	{
		if (check_all_philos(data))
			return (NULL);
		if (all_ate_enough(data))
		{
			pthread_mutex_lock(&data->death_mutex);
			data->someone_died = 1;
			pthread_mutex_unlock(&data->death_mutex);
			return (NULL);
		}
		usleep(1000);
	}
	return (NULL);
}
