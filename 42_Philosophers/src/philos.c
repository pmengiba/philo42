#include "../include/philo.h"

int	create_philos(t_data *d)
{
	int	i;
	int	j;

	i = 0;
	while (i < d->n)
	{
		if (pthread_create(&d->philos[i].thread, NULL,
				philo_routine, &d->philos[i]) != 0)
		{
			j = 0;
			while (j < i)
			{
				pthread_join(d->philos[j].thread, NULL);
				j++;
			}
			return (1);
		}
		i++;
	}
	return (0);
}

void	join_threads(t_data *d)
{
	int	i;

	i = 0;
	while (i < d->n)
	{
		pthread_join(d->philos[i].thread, NULL);
		i++;
	}
}

int	all_ate_enough(t_data *data)
{
	int	i;
	int	count;

	if (data->number_of_meals == -1)
		return (0);
	count = 0;
	i = 0;
	while (i < data->n)
	{
		pthread_mutex_lock(&data->philos[i].meal_mutex);
		if (data->philos[i].meals_eaten >= data->number_of_meals)
			count++;
		pthread_mutex_unlock(&data->philos[i].meal_mutex);
		i++;
	}
	return (count == data->n);
}

