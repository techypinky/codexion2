#include "../codexion.h"

static int	start_monitor(t_manager *mng)
{
	if (pthread_create(&mng->monitor_thread, NULL,
			monitor_routine, mng) != 0)
	{
		fprintf(stderr, "Error: could not create monitor thread.\n");
		return (0);
	}
	mng->monitor_created = true;
	return (1);
}

static int	create_coder_threads(t_manager *mng)
{
	int	i;

	i = 0;
	while (i < mng->arg->number_of_coders)
	{
		mng->routine_args[i].coder = &mng->coders[i];
		mng->routine_args[i].manager = mng;
		if (pthread_create(&mng->coders_threads[i], NULL,
				coder_routine, &mng->routine_args[i]) != 0)
			return (0);
		mng->threads_created++;
		i++;
	}
	return (1);
}

static void	join_simulation_threads(t_manager *mng)
{
	int	i;

	i = 0;
	while (i < mng->threads_created)
	{
		pthread_join(mng->coders_threads[i], NULL);
		i++;
	}
	set_ended(mng);
	pthread_join(mng->monitor_thread, NULL);
	mng->monitor_created = false;
}

int	start_simulation(t_manager *mng)
{
	if (!start_monitor(mng))
		return (0);
	if (!create_coder_threads(mng))
	{
		set_ended(mng);
		join_simulation_threads(mng);
		fprintf(stderr, "Error: could not create all coder threads.\n");
		return (0);
	}
	join_simulation_threads(mng);
	return (1);
}
