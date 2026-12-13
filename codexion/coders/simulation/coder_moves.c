#include "../codexion.h"


void	compile_coder(t_coder *coder, t_manager *mng)
{
	wait_ms(mng, mng->arg->time_to_compile);
	pthread_mutex_lock(&mng->state_mutex);
	if (!mng->is_ended)
	{
		coder->number_of_compiles_required++;
		event_notify_locked(mng);
	}
	pthread_mutex_unlock(&mng->state_mutex);
}


void	debug_coder(t_coder *coder, t_manager *mng)
{
	pthread_mutex_lock(&mng->state_mutex);
	if (!mng->is_ended)
		log_event(mng, coder, "is debugging");
	pthread_mutex_unlock(&mng->state_mutex);
	wait_ms(mng, mng->arg->time_to_debug);
}

void	refactor_coder(t_coder *coder, t_manager *mng)
{
	pthread_mutex_lock(&mng->state_mutex);
	if (!mng->is_ended)
		log_event(mng, coder, "is refactoring");
	pthread_mutex_unlock(&mng->state_mutex);
	wait_ms(mng, mng->arg->time_to_refactor);
}
