#include "../codexion.h"

static void	enqueue_request(t_coder *coder, t_manager *mng)
{
	coder->request_sequence = mng->next_sequence++;
	heap_push(mng, coder->left_dongle, coder);
	heap_push(mng, coder->right_dongle, coder);
	event_notify_locked(mng);
}

static void	remove_coder_requests(t_coder *coder, t_manager *mng)
{
	heap_remove(mng, coder->left_dongle, coder);
	heap_remove(mng, coder->right_dongle, coder);
}

void	acquire_dongles(t_coder *coder, t_manager *mng)
{
	enqueue_request(coder, mng);
	while (!mng->is_ended && !dongles_available(coder, mng))
		short_wait(mng);
	remove_coder_requests(coder, mng);
	if (mng->is_ended)
	{
		event_notify_locked(mng);
		return ;
	}
	log_event(mng, coder, "has taken a dongle");
	log_event(mng, coder, "has taken a dongle");
	coder->last_compile_start = get_rel_time(mng);
	coder->deadline = coder->last_compile_start
		+ mng->arg->time_to_burnout;
	event_notify_locked(mng);
	log_event(mng, coder, "is compiling");
}
