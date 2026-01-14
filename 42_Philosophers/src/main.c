#include "../include/philo.h"

static int	start_simulation(t_data *data)
{
	if (create_philos(data) != 0)
	{
		cleanup_data(data);
		return (1);
	}
	if (pthread_create(&data->monitor, NULL, monitor_routine, data) != 0)
	{
		join_threads(data);
		cleanup_data(data);
		return (1);
	}
	pthread_join(data->monitor, NULL);
	join_threads(data);
	cleanup_data(data);
	return (0);
}

int	main(int argc, char *argv[])
{
	t_data	data;

	if (parse_args(argc, argv, &data) != 0)
		return (1);
	if (data.number_of_philosophers == 1)
		return (handle_one_philo(&data));
	init_data(&data);
	return (start_simulation(&data));
}

