#include "../codexion.h"

void	short_wait(t_manager *mng)
{
	struct timespec	ts;
	unsigned long	generation;

	generation = mng->state_event.generation;
	clock_gettime(CLOCK_REALTIME, &ts);
	ts.tv_nsec += 1000000L;
	if (ts.tv_nsec >= 1000000000L)
	{
		ts.tv_sec++;
		ts.tv_nsec -= 1000000000L;
	}
	event_wait_locked(mng, generation, &ts);
}
