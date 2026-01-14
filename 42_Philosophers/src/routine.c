#include "../include/philo.h"

static void	philo_eat(t_philo *philo)
{
	print_status(philo, "is eating");
	pthread_mutex_lock(&philo->meal_mutex);
	philo->last_meal = get_time();
	philo->meals_eaten++;
	pthread_mutex_unlock(&philo->meal_mutex);
	ft_usleep(philo->data->time_to_eat);
}

static int	philo_take_forks(t_philo *philo)
{
	pthread_mutex_lock(&philo->data->forks[philo->left]);
	print_status(philo, "has taken a fork");
	if (philo->data->n == 1)
	{
		pthread_mutex_unlock(&philo->data->forks[philo->left]);
		return (1);
	}
	pthread_mutex_lock(&philo->data->forks[philo->right]);
	print_status(philo, "has taken a fork");
	return (0);
}

static void	philo_release_forks(t_philo *philo)
{
	pthread_mutex_unlock(&philo->data->forks[philo->right]);
	pthread_mutex_unlock(&philo->data->forks[philo->left]);
}

static int	philo_should_stop(t_philo *philo)
{
	if (philo->data->number_of_meals > 0
		&& philo->meals_eaten >= philo->data->number_of_meals)
		return (1);
	return (0);
}

void	*philo_routine(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	if (philo->id % 2 == 0)
		usleep(1000);
	while (!check_death(philo))
	{
		if (philo_take_forks(philo))
			return (NULL);
		philo_eat(philo);
		philo_release_forks(philo);
		if (philo_should_stop(philo))
			break ;
		print_status(philo, "is sleeping");
		ft_usleep(philo->data->time_to_sleep);
		print_status(philo, "is thinking");
	}
	return (NULL);
}
