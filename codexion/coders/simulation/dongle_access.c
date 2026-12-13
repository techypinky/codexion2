#include "../codexion.h"

static void	lock_dongle_pair(t_dongle *a, t_dongle *b)
{
	if (a->id < b->id)
	{
		pthread_mutex_lock(&a->mutex);
		pthread_mutex_lock(&b->mutex);
	}
	else
	{
		pthread_mutex_lock(&b->mutex);
		pthread_mutex_lock(&a->mutex);
	}
}

static void	unlock_dongle_pair(t_dongle *a, t_dongle *b)
{
	if (a->id < b->id)
	{
		pthread_mutex_unlock(&b->mutex);
		pthread_mutex_unlock(&a->mutex);
	}
	else
	{
		pthread_mutex_unlock(&a->mutex);
		pthread_mutex_unlock(&b->mutex);
	}
}

int	dongles_available(t_coder *coder, t_manager *mng)
{
	t_dongle	*left;
	t_dongle	*right;
	long long	now;
	int			ready;

	left = coder->left_dongle;
	right = coder->right_dongle;
	now = get_rel_time(mng);
	ready = 0;
	if (heap_top(left) == coder && heap_top(right) == coder)
	{
		lock_dongle_pair(left, right);
		if (!left->is_used && !right->is_used
			&& left->cooldown_end <= now && right->cooldown_end <= now)
		{
			ready = 1;
			left->is_used = true;
			right->is_used = true;
		}
		unlock_dongle_pair(left, right);
	}
	return (ready);
}

void	release_dongles(t_coder *coder, t_manager *mng)
{
	long long	release_time;
	long long	end;

	lock_dongle_pair(coder->left_dongle, coder->right_dongle);
	coder->left_dongle->is_used = false;
	coder->right_dongle->is_used = false;
	release_time = get_rel_time(mng);
	end = release_time + mng->arg->dongle_cooldown;
	coder->left_dongle->cooldown_end = end;
	coder->right_dongle->cooldown_end = end;
	unlock_dongle_pair(coder->left_dongle, coder->right_dongle);
	event_notify_locked(mng);
}
