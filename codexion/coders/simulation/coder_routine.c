#include "../codexion.h"

static void	wait_alone(t_coder *coder, t_manager *mng)
{
	log_event(mng, coder, "has taken a dongle");
	while (!mng->is_ended)
		short_wait(mng);
}

static void	run_coder_cycle(t_coder *coder, t_manager *mng)
{
	acquire_dongles(coder, mng);
	if (mng->is_ended)
		return ;
	pthread_mutex_unlock(&mng->state_mutex);
	compile_coder(coder, mng);
	pthread_mutex_lock(&mng->state_mutex);
	if (mng->is_ended)
		return ;
	release_dongles(coder, mng);
	if (coder->number_of_compiles_required
		>= mng->arg->number_of_compiles_required)
		return ;
	pthread_mutex_unlock(&mng->state_mutex);
	debug_coder(coder, mng);
	refactor_coder(coder, mng);
	pthread_mutex_lock(&mng->state_mutex);
}

static void	finish_coder(t_coder *coder, t_manager *mng)
{
	if (coder->number_of_compiles_required
		>= mng->arg->number_of_compiles_required)
		coder->finished = true;
	event_notify_locked(mng);
}

void	*coder_routine(void *arg)
{
	t_routine_arg	*ra;
	t_coder			*coder;
	t_manager		*mng;

	ra = arg;
	coder = ra->coder;
	mng = ra->manager;
	pthread_mutex_lock(&mng->state_mutex);
	if (mng->arg->number_of_coders == 1
		&& mng->arg->number_of_compiles_required > 0)
		wait_alone(coder, mng);
	while (!mng->is_ended
		&& coder->number_of_compiles_required
		< mng->arg->number_of_compiles_required)
	{
		run_coder_cycle(coder, mng);
		if (mng->is_ended)
			break ;
	}
	finish_coder(coder, mng);
	pthread_mutex_unlock(&mng->state_mutex);
	return (NULL);
}
